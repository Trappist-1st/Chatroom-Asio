//
// Created by 宋彻 on 2025/3/21.
//
#include "chat_server.h"
#include <iostream>
#include <cstring>
#include <asio/write.hpp>

void chat_room::join(const chat_participant_ptr& participant){
    participants_.insert(participant);
    for(const auto& msg :recent_msgs_){
        participant->deliver(msg);
    }
}

void chat_room::leave(const chat_participant_ptr& participant){
    participants_.erase(participant);
}

void chat_room::deliver(const std::string &msg) {
    recent_msgs_.push_back(msg);
    while(recent_msgs_.size()>max_recent_msgs){
        recent_msgs_.pop_front();
    }

    for(const auto& participant : participants_){
        participant->deliver(msg);
    }
}

chat_session::chat_session(asio::ip::tcp::socket socket, chat_room &room) :socket_(std::move(socket)),room_(room){}

void chat_session::start(){
    room_.join(shared_from_this());
    do_read_header();
}

void chat_session::deliver(const std::string& msg){
    bool write_in_progress = !write_msgs_.empty();
    write_msgs_.push_back(msg);
    if(!write_in_progress){
        do_write();
    }
}

void chat_session::do_read_header(){
    auto self(shared_from_this());
    socket_.async_read_some(
            asio::buffer(read_msg_,sizeof(uint32_t)),
            [this,self](std::error_code ec, std::size_t /*length*/){
                if(!ec){
                    uint32_t msg_length;
                    std::memcpy(&msg_length,read_msg_,sizeof(uint32_t));
                    do_read_body();
                }else{
                    room_.leave(shared_from_this());
                }
            });
}

void chat_session::do_read_body(){
    auto self(shared_from_this());
    uint32_t msg_length;
    std::memcpy(&msg_length,read_msg_,sizeof(uint32_t));

    socket_.async_read_some(
            asio::buffer(read_msg_, msg_length),
            [this, self, msg_length](std::error_code ec, std::size_t /*length*/) {
                if (!ec) {
                    std::string message(read_msg_, msg_length);
                    std::cout << "Message received: " << message << std::endl;
                    room_.deliver(message);
                    do_read_header();
                } else {
                    room_.leave(shared_from_this());
                }
            });
}

void chat_session::do_write() {
    auto self(shared_from_this());

    uint32_t msg_length = write_msgs_.front().length();
    asio::async_write(
            socket_,
     asio::buffer(&msg_length, sizeof(uint32_t)),
            [this, self](std::error_code ec, std::size_t /*length*/) {
                if (!ec) {
                    asio::async_write(
                            socket_,
                            asio::buffer(write_msgs_.front().c_str(),write_msgs_.front().length()),
                            [this,self](std::error_code ec,std::size_t/*length*/){
                                if(!ec){
                                    write_msgs_.pop_front();
                                    if (!write_msgs_.empty()) {
                                        do_write();
                                    }
                                }else{
                                    room_.leave(shared_from_this());
                                }
                            });
                } else {
                    room_.leave(shared_from_this());
                }
            });
}

chat_server::chat_server(asio::io_context& io_context, const asio::ip::tcp::endpoint& endpoint) : acceptor_(io_context, endpoint) {
    do_accept();
}

void chat_server::do_accept(){
    acceptor_.async_accept(
            [this](std::error_code ec, asio::ip::tcp::socket socket){
                if(!ec){
                    std::make_shared<chat_session>(std::move(socket),room_)->start();
                }
                do_accept();
            });
}
//
// Created by 宋彻 on 2025/3/21.
//
#include "chat_client.h"
#include <iostream>
#include <cstring>

chat_client::chat_client(asio::io_context& io_context, const asio::ip::tcp::resolver::results_type& endpoints)
    : io_context_(io_context),socket_(io_context){
    do_connect(endpoints);
}

void chat_client::set_on_message(std::function<void(const std::string&)> callback) {
    on_message_ = callback;
}

void chat_client::write(const std::string& msg){
    asio::post(io_context_,
               [this,msg](){
        bool write_in_progress = !write_msgs_.empty();
        // 添加用户名前缀到消息
        std::string full_msg = username_ + ": " + msg;
        write_msgs_.push_back(full_msg);
        if(!write_in_progress){
            do_write();
        }
    });
}

void chat_client::close() {
    asio::post(io_context_, [this]() { socket_.close(); });
}

void chat_client::do_connect(const asio::ip::tcp::resolver::results_type& endpoints) {
    asio::async_connect(socket_, endpoints,
                        [this](std::error_code ec, const asio::ip::tcp::endpoint&) {
                            if (!ec) {
                                do_read_header();
                            }
                        });
}

void chat_client::do_read_header() {
    asio::async_read(socket_,
                     asio::buffer(read_msg_, sizeof(uint32_t)),
                     [this](std::error_code ec, std::size_t /*length*/) {
                         if (!ec) {
                             do_read_body();
                         } else {
                             socket_.close();
                         }
                     });
}

void chat_client::do_read_body() {
    uint32_t msg_length;
    std::memcpy(&msg_length, read_msg_, sizeof(uint32_t));

    asio::async_read(socket_,
                     asio::buffer(read_msg_, msg_length),
                     [this, msg_length](std::error_code ec, std::size_t /*length*/) {
                         if (!ec) {
                             std::string message(read_msg_, msg_length);
                             if (on_message_) {
                                 on_message_(message);
                             }
                             do_read_header();
                         } else {
                             socket_.close();
                         }
                     });
}

void chat_client::do_write() {
    uint32_t msg_length = write_msgs_.front().length();

    asio::async_write(socket_,
                      asio::buffer(&msg_length, sizeof(uint32_t)),
                      [this](std::error_code ec, std::size_t /*length*/) {
                          if (!ec) {
                              asio::async_write(socket_,
                                                asio::buffer(write_msgs_.front().c_str(), write_msgs_.front().length()),
                                                [this](std::error_code ec, std::size_t /*length*/) {
                                                    if (!ec) {
                                                        write_msgs_.pop_front();
                                                        if (!write_msgs_.empty()) {
                                                            do_write();
                                                        }
                                                    } else {
                                                        socket_.close();
                                                    }
                                                });
                          } else {
                              socket_.close();
                          }
                      });
}
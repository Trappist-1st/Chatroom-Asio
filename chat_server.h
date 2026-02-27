//
// Created by 宋彻 on 2025/3/21.
//

#pragma once
#include <iostream>
#include <deque>
#include <set>
#include <memory>
#include <string>
#include <asio/ip/tcp.hpp>

//forward declaration
class chat_participant;

typedef std::deque<std::string> message_queue;

class chat_participant{
public:
    virtual ~chat_participant(){}
    virtual void deliver(const std::string& msg) = 0;
};

typedef std::shared_ptr<chat_participant> chat_participant_ptr;

//Chat room class that manages participants and delivers messages
class chat_room{
public:
    void join(const chat_participant_ptr& participant);
    void leave(const chat_participant_ptr& participant);
    void deliver(const std::string& msg);

private:
    std::set<chat_participant_ptr > participants_;
    enum{max_recent_msgs = 100};
    message_queue recent_msgs_;
};

// Session class that handles individual connections
class chat_session: public chat_participant,public std::enable_shared_from_this<chat_session>{
public:
    chat_session(asio::ip::tcp::socket socket, chat_room& room);

    void start();
    void deliver(const std::string& msg) override;

private:
    void do_read_header();
    void do_read_body();
    void do_write();

    asio::ip::tcp::socket socket_;
    chat_room& room_;
    //chat_participant_ptr participant_;
    enum{max_length = 1024};
    message_queue write_msgs_;
    char read_msg_[max_length];
};

//Server class that accepts incoming connections
class chat_server{
public:
    chat_server(asio::io_context& io_context,const asio::ip::tcp::endpoint& endpoint);

private:
    void do_accept();

    asio::ip::tcp::acceptor acceptor_;
    chat_room room_;
};
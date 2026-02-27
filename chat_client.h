//
// Created by 宋彻 on 2025/3/21.
//

#pragma once

#include <asio.hpp>
#include <deque>
#include <string>
#include <memory>
#include <functional>

typedef std::deque<std::string> message_queue;

class chat_client{
public:
    chat_client(asio::io_context& io_context, const asio::ip::tcp::resolver::results_type& endpoints);

    void write(const std::string& msg);
    void close();

    //Set callback for messages are received
    void set_on_message(std::function<void(const std::string&)> callback);
    
    // 添加设置用户名的方法
    void set_username(const std::string& name) { username_ = name; }
    const std::string& get_username() const { return username_; }

private:
    void do_connect(const asio::ip::tcp::resolver::results_type& endpoints);
    void do_read_header();
    void do_read_body();
    void do_write();

    asio::io_context& io_context_;
    asio::ip::tcp::socket socket_;
    enum { max_length = 1024 };
    char read_msg_[max_length];
    message_queue write_msgs_;
    std::function<void(const std::string&)> on_message_;
    std::string username_; // 添加用户名属性
};

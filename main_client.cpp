//
// Created by 宋彻 on 2025/3/21.
//
#include "chat_client.h"
#include <iostream>
#include <thread>
#include <atomic>

int main() {
    try {
        // Use hardcoded host and port instead of command line arguments
        const std::string host = "localhost";
        const std::string port = "8080";

        asio::io_context io_context;

        asio::ip::tcp::resolver resolver(io_context);
        auto endpoints = resolver.resolve(host, port);

        chat_client client(io_context, endpoints);

        // 获取用户名
        std::string username;
        std::cout << "Please enter your username: ";
        std::getline(std::cin, username);
        client.set_username(username);

        // Set message callback
        client.set_on_message([](const std::string& msg) {
            std::cout << msg << std::endl;
        });

        std::cout << "Connecting to chat server at " << host << ":" << port << std::endl;

        // Start a thread to run the io_context
        std::thread t([&io_context]() { io_context.run(); });

        std::atomic<bool> running{true};

        // Handle user input
        std::string line;
        std::cout << "Enter your chat messages (type 'quit' to exit):\n";
        while (running && std::getline(std::cin, line)) {
            if (line == "quit") {
                running = false;
                client.close();
                break;
            }

            client.write(line);
        }

        // Wait for the io_context thread to finish
        t.join();
    }
    catch (std::exception& e) {
        std::cerr << "Exception: " << e.what() << "\n";
    }

    return 0;
}
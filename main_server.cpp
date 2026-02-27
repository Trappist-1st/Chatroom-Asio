//
// Created by 宋彻 on 2025/3/21.
//
#include "chat_server.h"
#include <iostream>

int main() {
    try {
        // Use hardcoded port instead of command line arguments
        const int port = 8080;

        asio::io_context io_context;

        asio::ip::tcp::endpoint endpoint(asio::ip::tcp::v4(), port);
        chat_server server(io_context, endpoint);

        std::cout << "Chat server started on port " << port << std::endl;
        io_context.run();
    }
    catch (std::exception& e) {
        std::cerr << "Exception: " << e.what() << "\n";
    }

    return 0;
}
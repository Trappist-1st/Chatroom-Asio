cmake_minimum_required(VERSION 3.30)
project(chatroom_asio)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(asio CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_executable(Server main_server.cpp
        chat_server.h
        chat_client.h
        chat_server.cpp
        chat_client.cpp)
add_executable(Client main_client.cpp
        chat_server.h
        chat_client.h
        chat_server.cpp
        chat_client.cpp)


foreach(target IN ITEMS Server Client)
    target_link_libraries(${target} PRIVATE
            asio::asio
            nlohmann_json::nlohmann_json
            )
    if(WIN32)
        target_link_libraries(${target} PRIVATE ws2_32 mswsock)
    endif()
endforeach()

target_include_directories(Server PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(Client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
# Chatroom-ASIO

一个基于 ASIO 的简单 C++ 多人聊天室项目，支持多客户端同时在线聊天。

## 项目简介

这是一个使用现代 C++ 和 ASIO 库实现的轻量级聊天室应用程序，包含服务器端和客户端。服务器可以处理多个客户端的并发连接，客户端之间可以实时进行消息通信。

## 功能特性

- ✅ 支持多客户端并发连接
- ✅ 实时消息广播
- ✅ 用户名设置
- ✅ 消息历史记录（最近100条）
- ✅ 异步 I/O 操作
- ✅ 跨平台支持（Windows/Linux/MacOS）

## 技术栈

- **语言**: C++20
- **网络库**: ASIO (异步 I/O)
- **JSON库**: nlohmann_json
- **构建工具**: CMake 3.30+

## 依赖项

在编译之前，需要安装以下依赖：

- CMake (>= 3.30)
- C++20 编译器（GCC 10+, Clang 10+, MSVC 2019+）
- ASIO 库
- nlohmann_json 库

### 使用 vcpkg 安装依赖（推荐）

```bash
vcpkg install asio
vcpkg install nlohmann-json
```

## 编译和构建

### 方法一：使用 CMake 命令行

```bash
# 创建构建目录
mkdir build
cd build

# 配置项目
cmake .. -DCMAKE_TOOLCHAIN_FILE=[vcpkg根目录]/scripts/buildsystems/vcpkg.cmake

# 编译
cmake --build .
```

### 方法二：使用 CLion

1. 在 CLion 中打开项目
2. 配置 CMake 工具链（确保 vcpkg 已集成）
3. 点击构建按钮即可编译

## 使用方法

### 启动服务器

```bash
# Windows
.\Server.exe

# Linux/MacOS
./Server
```

服务器将在 **8080** 端口启动并等待客户端连接。

### 启动客户端

```bash
# Windows
.\Client.exe

# Linux/MacOS
./Client
```

1. 启动客户端后，首先输入您的用户名
2. 连接成功后，即可开始发送消息
3. 输入 `quit` 退出聊天室

### 多客户端测试

可以同时启动多个客户端实例进行测试，所有客户端发送的消息都会广播给其他在线用户。

## 项目结构

```
chatroom-asio/
├── chat_server.h          # 服务器类声明
├── chat_server.cpp        # 服务器类实现
├── chat_client.h          # 客户端类声明
├── chat_client.cpp        # 客户端类实现
├── main_server.cpp        # 服务器入口
├── main_client.cpp        # 客户端入口
├── CMakeLists.txt         # CMake 构建配置
└── README.md              # 项目说明文档
```

## 核心组件

### chat_room
聊天室管理类，负责：
- 管理所有参与者（participants）
- 广播消息到所有在线用户
- 维护最近的消息历史

### chat_session
会话类，每个客户端连接对应一个会话实例，负责：
- 处理单个客户端的连接
- 异步读写消息
- 消息的序列化和反序列化

### chat_client
客户端类，负责：
- 连接到服务器
- 发送和接收消息
- 用户名管理
- 消息回调处理

## 消息协议

消息使用简单的头部+正文格式：
- **头部**: 4字节，表示消息正文长度
- **正文**: 实际消息内容（最大1024字节）

## 注意事项

- 默认服务器地址：`localhost`
- 默认服务器端口：`8080`
- 最大消息长度：1024字节
- 消息历史记录：最多保留100条

## 开发环境

本项目在以下环境中开发和测试：
- Windows 10/11
- CLion IDE
- MSVC 编译器
- vcpkg 包管理器

## 许可证

本项目仅供学习和交流使用。

## 作者

Roboute Guilliman

## 更新日志

- **2025/3/21**: 初始版本，实现基本聊天功能

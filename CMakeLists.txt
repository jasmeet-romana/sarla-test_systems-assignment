cmake_minimum_required(VERSION 3.16)
project(StudentTestSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(server
    server/main.cpp
    server/StudentManager.cpp
    server/CSV.cpp
    server/WsServer.cpp
)

target_include_directories(server PRIVATE server)
target_link_libraries(server PRIVATE Threads::Threads)

add_executable(client
    client/main.cpp
    client/WsClient.cpp
)

target_include_directories(client PRIVATE client)
target_link_libraries(client PRIVATE Threads::Threads)
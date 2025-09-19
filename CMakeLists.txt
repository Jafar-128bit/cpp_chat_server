cmake_minimum_required(VERSION 3.10)
project(HttpServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED COMPONENTS system)

include_directories(include ${Boost_INCLUDE_DIRS})

add_executable(HttpServer
    src/main.cpp
    src/server.cpp
)

target_link_libraries(HttpServer PRIVATE ${Boost_LIBRARIES})

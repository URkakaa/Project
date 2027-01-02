cmake_minimum_required(VERSION 3.20)
project(HelloWorld LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(Hello_World
    Hollo_World.cpp
    myfunc.cpp
)

target_include_directories(Hello_World PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

cmake_minimum_required(VERSION 3.0)
project(tcp-client)

add_executable(tcp-client main.cpp)

target_compile_options(tcp-client PUBLIC -std=c++20 -Wall -Wfloat-conversion)

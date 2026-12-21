cmake_minimum_required(VERSION 3.24)
project(oyun C)

set(CMAKE_C_STANDARD 11)

find_package(raylib REQUIRED)

add_executable(oyun main.c)

target_link_libraries(oyun PRIVATE raylib)
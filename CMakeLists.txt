cmake_minimum_required(VERSION 3.3)
project(net-d11)

link_directories(${CMAKE_SOURCE_DIR})
set(CMAKE_C_FLAGS "-std=c99 -g -Wall")

add_executable(game_text game_text.c)

target_link_libraries(game_text game)

cmake_minimum_required(VERSION 3.3)
project(net-d11)
include(CTest)
enable_testing()

link_directories(${CMAKE_SOURCE_DIR})
set(CMAKE_C_FLAGS "-std=c99 -g -Wall")

add_executable(game_text game_text.c)

target_link_libraries(game_text game)


add_executable(game_test_borucoglu game_test_borucoglu.c)
add_test(test_borucoglu_dummy ./game_test_borucoglu dummy)
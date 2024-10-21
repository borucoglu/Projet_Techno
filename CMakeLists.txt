cmake_minimum_required(VERSION 3.3)
project(net-d11)
include(CTest)
enable_testing()



include(CTest)
enable_testing()


link_directories(${CMAKE_SOURCE_DIR})
set(CMAKE_C_FLAGS "-std=c99 -g -Wall")

add_executable(game_text game_text.c)
target_link_libraries(game_text game)



add_executable(game_test_borucoglu game_test_borucoglu.c)
target_link_libraries(game_test_borucoglu game.a)
add_test(test_borucoglu_test_game_new_empty ./game_test_borucoglu game_new_empty)
add_test(test_borucoglu_test_game_equal ./game_test_borucoglu game_equal)


add_executable(game_test_hkarapetyan game_test_hkarapetyan.c)
add_test(test_hkarapetyan_dummy ./game_test_hkarapetyan dummy)

add_executable(game_test_tardeven game_test_tardeven.c)
add_test(test_tardeven_dummy ./game_test_tardeven dummy)


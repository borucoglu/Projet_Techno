cmake_minimum_required(VERSION 3.3)
project(net-d11)
include(CTest)
enable_testing()

link_directories(${CMAKE_SOURCE_DIR})
set(CMAKE_C_FLAGS "-std=c99 -g -Wall")

add_executable(game_text game_text.c)
target_link_libraries(game_text game)



add_executable(game_test_borucoglu game_test_borucoglu.c)
target_link_libraries(game_test_borucoglu libgame.a)
add_test(test_borucoglu_dummy ./game_test_borucoglu dummy)
add_test(test_borucoglu_test_game_new_empty ./game_test_borucoglu game_new_empty)
add_test(test_borucoglu_test_game_equal ./game_test_borucoglu game_equal)


add_executable(game_test_hkarapetyan game_test_hkarapetyan.c)
target_link_libraries(game_test_hkarapetyan libgame.a)
add_test(test_hkarapetyan_dummy ./game_test_hkarapetyan dummy)
add_test(test_hkarapetyan_delete ./game_test_hkarapetyan delete)
add_test(test_hkarapetyan_delete_null ./game_test_hkarapetyan delete_null)
add_test(test_hkarapetyan_print ./game_test_hkarapetyan print)
add_test(test_hkarapetyan_won_lose ./game_test_hkarapetyan won_lose)
add_test(test_hkarapetyan_double_won ./game_test_hkarapetyan double_won)
add_test(test_hkarapetyan_double_lose ./game_test_hkarapetyan double_lose)
add_test(test_hkarapetyan_set_shape ./game_test_hkarapetyan set_shape)
add_test(test_hkarapetyan_set_shape_empty ./game_test_hkarapetyan set_shape_empty)
add_test(test_hkarapetyan_new_valid ./game_test_hkarapetyan new_valid)
add_test(test_hkarapetyan_new_both_null ./game_test_hkarapetyan new_both_null)
add_test(test_hkarapetyan_new_shape_null ./game_test_hkarapetyan new_shape_null)
add_test(test_hkarapetyan_new_orientation_null ./game_test_hkarapetyan new_orientation_null)
add_test(test_hkarapetyan_get_adjacent_squares_valid ./game_test_hkarapetyan get_adjacent_squares_valid)
add_test(test_hkarapetyan_get_adjacent_square_north ./game_test_hkarapetyan get_adjacent_square_north)
add_test(test_hkarapetyan_get_adjacent_square_south ./game_test_hkarapetyan get_adjacent_square_south)
add_test(test_hkarapetyan_get_adjacent_square_east ./game_test_hkarapetyan get_adjacent_square_east)
add_test(test_hkarapetyan_get_adjacent_square_west ./game_test_hkarapetyan get_adjacent_square_west)


add_executable(game_test_tardeven game_test_tardeven.c)
target_link_libraries(game_test_tardeven libgame.a)
add_test(test_tardeven_dummy ./game_test_tardeven dummy)
add_test(test_tardeven_copy ./game_test_tardeven copy)
add_test(test_tardeven_set_orientation ./game_test_tardeven set_orientation)
add_test(test_tardeven_get_orientation ./game_test_tardeven get_orientation)
add_test(test_tardeven_reset_orientation ./game_test_tardeven reset_orientation)
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"

int test_dummy(void){
    return EXIT_SUCCESS;
}

bool test_game_copy(void){
    game initial_game = game_default();
    game copied_game = game_copy(initial_game);

    bool same_piece = true;
    for(int i = 0; i < DEFAULT_SIZE; i++){
        for(int j = 0; j < DEFAULT_SIZE;j++){
            if (game_get_piece_shape(initial_game,i,j) != game_get_piece_shape(copied_game,i,j) || game_get_piece_orientation(initial_game,i,j) != game_get_piece_orientation(copied_game,i,j)){
                same_piece = false;
            }
        }
    }
    game_delete(initial_game);
    game_delete(copied_game);
    
    return same_piece;
}

bool test_game_set_piece_orientation(void){
    game g = game_new_empty();
    direction d[] = {NORTH, SOUTH, EAST, WEST};
    for(int i = 0; i < 4; i++){
        game_set_piece_orientation(g,0,0,d[i]);

        if (game_get_piece_orientation(g,0,0) != d[i]){
            game_delete(g);
            return false;
        }
    }
    game_delete(g);
    return true;
}

bool test_game_get_piece_orientation(void){
    game g = game_new_empty();
    direction d[] = {NORTH, SOUTH, EAST, WEST};
    for(int i = 0; i < 4; i++){
        game_set_piece_orientation(g,0,0,d[i]);

        if (game_get_piece_orientation(g,0,0) != d[i]){
            game_delete(g);
            return false;
        }
    }
    game_delete(g);
    return true;
}

bool test_game_reset_orientation(void){
    game g = game_default();
    game_set_piece_orientation(g,0,0,WEST);
    game_set_piece_orientation(g,0,1,SOUTH);
    game_set_piece_orientation(g,1,1,EAST);
    game_reset_orientation(g);

    for(int i = 0; i < DEFAULT_SIZE; i++){
        for(int j = 0; j < DEFAULT_SIZE; j++){
            if (game_get_piece_orientation(g,i,j) != NORTH){
                game_delete(g);
                return false;
            }
        }
    }
    game_delete(g);
    return true;
}

#include <stdbool.h>

bool test_game_default(void) {
    game g = game_default();

    shape expected_shapes[5][5] = {
        {CORNER, ENDPOINT, ENDPOINT, CORNER, ENDPOINT},
        {TEE, TEE, TEE, TEE, TEE},
        {ENDPOINT, ENDPOINT, TEE, ENDPOINT, SEGMENT},
        {ENDPOINT, TEE, TEE, CORNER, SEGMENT},
        {ENDPOINT, TEE, ENDPOINT, ENDPOINT, ENDPOINT}
    };

    direction expected_directions[5][5] = {
        {WEST, NORTH, WEST, NORTH, SOUTH},
        {SOUTH, WEST, NORTH, EAST, EAST},
        {EAST, NORTH, WEST, WEST, EAST},
        {SOUTH, SOUTH, NORTH, WEST, NORTH},
        {EAST, WEST, SOUTH, EAST, SOUTH}
    };

    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_piece_shape(g, i, j) != expected_shapes[i][j] ||
                game_get_piece_orientation(g, i, j) != expected_directions[i][j]) {
                game_delete(g);
                return false;
            }
        }
    }

    game_delete(g);
    return true;
}


int main(int arg, char* argc[]){
    bool ok = false;
    if (strcmp(argc[1],"dummy") == 0){
        if (arg == 2){
            ok = true;
        }
        else{
            ok = test_dummy();
        }
    }
    else if(strcmp(argc[1],"copy") == 0){
        ok = test_game_copy();
    }
    else if(strcmp(argc[1],"set_orientation") == 0){
        ok = test_game_set_piece_orientation();
    }
    else if(strcmp(argc[1],"get_orientation") == 0){
        ok = test_game_get_piece_orientation();
    }
    else if(strcmp(argc[1],"reset_orientation") == 0){
        ok = test_game_reset_orientation();
    }
    else if(strcmp(argc[1],"game_default") == 0){
        ok = test_game_default();
    }
    if(ok){
        fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argc[1]);
        return EXIT_SUCCESS;
    }
    else{
        fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argc[1]);
        return EXIT_FAILURE;
    }
}
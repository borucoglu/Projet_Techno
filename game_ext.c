#include "game_ext.h"
#include "game_aux.h"
#include "game_struct.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
    if (nb_rows == 0 || nb_cols == 0){
        return NULL;
    }

    game g = malloc(sizeof(struct game_s));
    g->shapes = malloc(nb_rows * nb_cols * sizeof(shape));
    g->orientations = malloc(nb_rows * nb_cols * sizeof(direction));

    for (int i = 0; i < nb_cols; i++) {
        for (int j = 0; j < nb_rows; j++){
            game_set_piece_shape(g, i, j, EMPTY);
            game_set_piece_orientation(g, i, j, NORTH);
        }
    }
    g->nb_cols = nb_cols;
    g->nb_rows = nb_rows;
    g->wrapping = wrapping;
    return g;
}

game game_new_ext(uint nb_rows, uint nb_cols, shape *shapes, direction *orientations, bool wrapping) {
  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  for (int i = 0; i < nb_cols; i++) {
    for (int j = 0; j < nb_rows; j++){
        g->orientations[i * nb_cols + j] = orientations ? orientations[i * nb_cols + j] : NORTH;
        g->shapes[i * nb_cols + j] = shapes ? shapes[i * nb_cols + j] : EMPTY;
    }
  }
  return g;
};

uint game_nb_rows(cgame g){
    assert( g != NULL);
    return g->nb_rows;
}

uint game_nb_cols(cgame g){
    assert( g != NULL);
    return g->nb_cols;
}

bool game_is_wrapping(cgame g){
    return g->wrapping;
}

void game_undo(game g){
    turn *t = last_move_history(g->log);
    if (t == NULL){
        printf("rien a annuler :(\n");
        return;
    }
    int inverse_move = (-t->move + NB_DIRS) % NB_DIRS;
    game_set_piece_orientation(g, t->i, t->j, (game_get_piece_orientation(g, t->i, t->j) + inverse_move) % NB_DIRS);
    rewind_history(g->log);
}

void game_redo(game g){
    turn *t = next_move_history(g->log);
     if (t == NULL){
        printf("rien a restorer :(\n");
        return;
    }
    game_play_move(g, t->i, t->j, t->move);
    continue_history(g->log);
}
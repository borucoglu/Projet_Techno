#include "game_ext.h"
#include "game_aux.h"
#include "game_struct.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
  if (nb_rows == 0 || nb_cols == 0) {
    return NULL;
  }

  game g = malloc(sizeof(struct game_s));
  g->shapes = malloc(nb_rows * nb_cols * sizeof(shape));
  g->orientations = malloc(nb_rows * nb_cols * sizeof(direction));

  g->nb_cols = nb_cols;
  g->nb_rows = nb_rows;
  g->wrapping = wrapping;
  g->log = create_history();
  // filling in each cell with empty shape and direction north
  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      game_set_piece_shape(g, i, j, EMPTY);
      game_set_piece_orientation(g, i, j, NORTH);
    }
  }
  return g;
}

game game_new_ext(uint nb_rows, uint nb_cols, shape *shapes,
                  direction *orientations, bool wrapping) {
  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  if (!g)
    return NULL;
  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      // set s to shape of cell [i][j] if shapes isnt null
      shape s = shapes ? shapes[i * nb_cols + j] : EMPTY;
      game_set_piece_shape(g, i, j, s);
      // same thing for orientations
      direction d = orientations ? orientations[i * nb_cols + j] : NORTH;
      game_set_piece_orientation(g, i, j, d);
    }
  }
  return g;
};

uint game_nb_rows(cgame g) {
  if (!g)
    return -1;
  return g->nb_rows;
}

uint game_nb_cols(cgame g) {
  if (!g)
    return -1;
  return g->nb_cols;
}

bool game_is_wrapping(cgame g) {
  if (!g)
    return false;
  return g->wrapping;
}

void game_undo(game g) {
  if (!g)
    return;
  // retrieve last move from history
  turn *t = last_move_history(g->log);
  if (t == NULL) {
    printf("warning: nothing to undo :(\n");
    return;
  }
  // calculate the inverse of last move in order to play it backwards
  int inverse_move = (-t->move + NB_DIRS) % NB_DIRS;
  game_set_piece_orientation(
      g, t->i, t->j,
      (game_get_piece_orientation(g, t->i, t->j) + inverse_move) % NB_DIRS);
  rewind_history(g->log);
}

void game_redo(game g) {
  if (!g)
    return;
  turn *t = next_move_history(g->log);
  if (t == NULL) {
    printf("warning: nothing to redo :(\n");
    return;
  }
  game_set_piece_orientation(
      g, t->i, t->j,
      (game_get_piece_orientation(g, t->i, t->j) + t->move) % NB_DIRS);
  continue_history(g->log);
}
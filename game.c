#include "game.h"
#include "game_aux.h"
#include "game_struct.h"
#include "history.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>


game game_new_empty(void) {
  game g = malloc(sizeof(struct game_s));
  g->shapes = malloc(DEFAULT_SIZE * DEFAULT_SIZE * sizeof(shape));
  g->orientations = malloc(DEFAULT_SIZE * DEFAULT_SIZE * sizeof(direction));
  for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    g->shapes[i] = EMPTY;
    g->orientations[i] = NORTH;
  }
  g->nb_cols = DEFAULT_SIZE;
  g->nb_rows = DEFAULT_SIZE;
  g->wrapping = false;
  return g;
};

game game_new(shape *shapes, direction *orientations) {
  game g = game_new_empty();
  for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    g->orientations[i] = orientations ? orientations[i] : NORTH;
    g->shapes[i] = shapes ? shapes[i] : EMPTY;
  }
  return g;
};

game game_copy(cgame g) {
  assert(g != NULL);
  game copied_game = game_new_empty();
  for (int i = 0; i < g->nb_cols; i++) {
    for (int j = 0; j < g->nb_rows; j++) {
      shape copied_shape = game_get_piece_shape(g, i, j);
      game_set_piece_shape(copied_game, i, j, copied_shape);
      direction copied_orientation = game_get_piece_orientation(g, i, j);
      game_set_piece_orientation(copied_game, i, j, copied_orientation);
    }
  }
  return copied_game;
};

bool game_equal(cgame g1, cgame g2, bool ignore_orientation) {
  assert(g1 != NULL && g2 != NULL);
  bool tester_shape = true;
  bool tester_direction = true;
  if((g1->nb_cols != g2->nb_cols) || (g1->nb_rows != g2->nb_rows)){
    return false;
  }

  for (int i = 0; i < g1->nb_rows * g1->nb_cols; i++) {
    tester_shape = (g1->shapes[i] == g2->shapes[i]);
    tester_direction = (g1->orientations[i] == g2->orientations[i]);
    if (!(tester_shape) || !(ignore_orientation || tester_direction))
      return false;
  }
  return true;
};

void game_delete(game g) {
  if (g == NULL) {
    return;
  }
  free(g->shapes);
  free(g->orientations);
  free(g);
  return;
};

void game_set_piece_shape(game g, uint i, uint j, shape s) {
  assert(g != NULL && i >= 0 && i < g->nb_cols && j >= 0 && j < g->nb_rows);
  g->shapes[i * (DEFAULT_SIZE) + j] = s;
};

void game_set_piece_orientation(game g, uint i, uint j, direction o) {
  assert(g != NULL && i >= 0 && i < g->nb_cols && j >= 0 && j < g->nb_rows);
  g->orientations[i * (DEFAULT_SIZE) + j] = o;
};

shape game_get_piece_shape(cgame g, uint i, uint j) {
  assert(g != NULL && i >= 0 && i < g->nb_cols && j >= 0 && j < g->nb_rows);
  return g->shapes[i * (DEFAULT_SIZE) + j];
};

direction game_get_piece_orientation(cgame g, uint i, uint j) {
  assert(g != NULL && i >= 0 && i < g->nb_cols && j >= 0 && j < g->nb_rows);
  return g->orientations[i * (DEFAULT_SIZE) + j];
}

static turn *create_turn(int i, int j, int move){
  turn *t = malloc(sizeof(turn));
  t->i = i;
  t->j = j;
  t->move = move;
  return t;
}


void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
  assert(g != NULL && i >= 0 && i < g->nb_cols && j >= 0 && j < g->nb_rows);
  game_set_piece_orientation(
      g, i, j,
      (game_get_piece_orientation(g, i, j) + nb_quarter_turns) % NB_DIRS);
  turn *t = create_turn(i, j, nb_quarter_turns);
  add_entry_history(*t, g->log);
};

bool game_won(cgame g) {
  assert(g != NULL);
  return (game_is_well_paired(g) && game_is_connected(g));
};

void game_reset_orientation(game g) {
  assert(g != NULL);
  for (int i = 0; i < g->nb_cols; i++) {
    for (int j = 0; j < g->nb_rows; j++) {
      game_set_piece_orientation(g, i, j, NORTH);
    }
  }
};

void game_shuffle_orientation(game g) {
  assert(g != NULL);
  for (int i = 0; i < g->nb_cols; i++) {
    for (int j = 0; j < g->nb_rows; j++) {
      game_set_piece_orientation(g, i, j, rand() % NB_DIRS);
    }
  }
};
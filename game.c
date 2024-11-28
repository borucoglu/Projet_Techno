#include "game.h"
#include "game_aux.h"
#include "game_struct.h"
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
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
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
  for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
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
  assert(g != NULL && i >= 0 && i < DEFAULT_SIZE && j >= 0 && j < DEFAULT_SIZE);
  g->shapes[i * (DEFAULT_SIZE) + j] = s;
};

void game_set_piece_orientation(game g, uint i, uint j, direction o) {
  assert(g != NULL && i >= 0 && i < DEFAULT_SIZE && j >= 0 && j < DEFAULT_SIZE);
  g->orientations[i * (DEFAULT_SIZE) + j] = o;
};

shape game_get_piece_shape(cgame g, uint i, uint j) {
  assert(g != NULL && i >= 0 && i < DEFAULT_SIZE && j >= 0 && j < DEFAULT_SIZE);
  return g->shapes[i * (DEFAULT_SIZE) + j];
};

direction game_get_piece_orientation(cgame g, uint i, uint j) {
  assert(g != NULL && i >= 0 && i < DEFAULT_SIZE && j >= 0 && j < DEFAULT_SIZE);
  return g->orientations[i * (DEFAULT_SIZE) + j];
}

void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
  assert(g != NULL && i >= 0 && i < DEFAULT_SIZE && j >= 0 && j < DEFAULT_SIZE);
  game_set_piece_orientation(
      g, i, j,
      (game_get_piece_orientation(g, i, j) + nb_quarter_turns) % NB_DIRS);
};

bool game_won(cgame g) {
  assert(g != NULL);
  return (game_is_well_paired(g) && game_is_connected(g));
};

void game_reset_orientation(game g) {
  assert(g != NULL);
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_orientation(g, i, j, NORTH);
    }
  }
};

void game_shuffle_orientation(game g) {
  assert(g != NULL);
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_orientation(g, i, j, rand() % NB_DIRS);
    }
  }
};
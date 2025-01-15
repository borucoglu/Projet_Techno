#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "history.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

game game_new_empty(void) { // creates a new game of default size, every shape
                            // is empty and every direction is north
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
  g->log = create_history();
  return g;
};

game game_new(shape *shapes,
              direction *orientations) { // creates new game with shapes and
                                         // directions initialized with given
                                         // arrays of shapes and directions.
  game g = game_new_empty();
  if (!g)
    return NULL;
  for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    g->orientations[i] = orientations ? orientations[i] : NORTH;
    g->shapes[i] = shapes ? shapes[i] : EMPTY;
  }
  return g;
};

game game_copy(
    cgame g) { // copies game into a new one, one cell at a time, and returns it
  if (!g)
    return NULL;
  int rows = game_nb_rows(g);
  int cols = game_nb_cols(g);
  game copied_game = game_new_empty_ext(rows, cols, game_is_wrapping(g));
  if (!copied_game)
    return NULL;
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      shape copied_shape = game_get_piece_shape(g, i, j);
      game_set_piece_shape(copied_game, i, j, copied_shape);
      direction copied_orientation = game_get_piece_orientation(g, i, j);
      game_set_piece_orientation(copied_game, i, j, copied_orientation);
    }
  }
  return copied_game;
};

bool game_equal(cgame g1, cgame g2,
                bool ignore_orientation) { // checks if two games are identical
  if (!g1 && !g2)
    return false;
  if ((g1->nb_cols != g2->nb_cols) || (g1->nb_rows != g2->nb_rows) ||
      (g1->wrapping != g2->wrapping)) { // insuring equal sizes
    return false;
  }

  bool tester_shape = true;
  bool tester_direction = true;

  for (int i = 0; i < g1->nb_rows * g1->nb_cols; i++) {
    tester_shape = (g1->shapes[i] == g2->shapes[i]);
    tester_direction = (g1->orientations[i] == g2->orientations[i]);
    if (!(tester_shape) ||
        !(ignore_orientation ||
          tester_direction)) // if incorrect shape or (not ignoring orientation
                             // and incorrect direction) (NOT(A OR B) == (NOT A)
                             // and (NOT B)
      return false;
  }
  return true;
};

void game_delete(game g) { // frees game
  if (g == NULL) {
    return;
  }
  free(g->shapes);
  free(g->orientations);
  free_history(g->log);
  free(g);
  return;
};

void game_set_piece_shape(game g, uint i, uint j,
                          shape s) { // sets given cell to given orientation
  if (!g)
    return;
  g->shapes[i * (g->nb_cols) + j] =
      s; // i*(number of columns) + j (in array) == [i][j] (in array of arrays)
};

void game_set_piece_orientation(
    game g, uint i, uint j,
    direction o) { // sets given cell to given orientations
  if (!g)
    return;
  g->orientations[i * (g->nb_cols) + j] = o; // refer to set piece shape
};

shape game_get_piece_shape(cgame g, uint i,
                           uint j) { // returns the shape of a given cell
  if (!g)
    return -1;
  return g->shapes[i * (g->nb_cols) + j]; // refer to set piece shape
};

direction
game_get_piece_orientation(cgame g, uint i,
                           uint j) { // returns the orientation of a given cell
  if (!g)
    return -1;
  return g->orientations[i * (g->nb_cols) + j]; // refer to set piece shape
}

void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
  if (!g)
    return;
  game_set_piece_orientation(
      g, i, j, // setting the orientation of cell i,j
      (game_get_piece_orientation(g, i, j) + nb_quarter_turns) %
          NB_DIRS); // add number of turns we want to make to the current
                    // orientation of the cell, (%NB_DIRS to ensure it's a valid
                    // direction)
  turn t = {
      .i = i,
      .j = j,
      .move =
          nb_quarter_turns}; // creating an entry of type turn for the history
  add_entry_history(t, g->log);
};

bool game_won(cgame g) { // checks that no cell has a mismatch and every cell is
                         // accessible from every other cell
  if (!g)
    return false;
  return (game_is_well_paired(g) && game_is_connected(g));
};

void game_reset_orientation(game g) {
  if (!g)
    return;
  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) {
      game_set_piece_orientation(g, i, j, NORTH);
    }
  }
};

void game_shuffle_orientation(game g) {
  if (!g)
    return;
  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) {
      game_set_piece_orientation(g, i, j, rand() % NB_DIRS);
    }
  }
};
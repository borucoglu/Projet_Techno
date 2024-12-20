#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

bool test_dummy(void) { return true; }

bool test_game_new_empty(void) {
  game g = game_new_empty();
  if (g == NULL) {
    game_delete(g);
    return false;
  }

  int size = DEFAULT_SIZE;
  int shape;
  int orientation;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      shape = game_get_piece_orientation(g, i, j);
      orientation = game_get_piece_orientation(g, i, j);
      if (shape != 0) {
        printf("shape not empty");
        game_delete(g);
        return false;
      } else if (orientation != 0) {
        printf("orientation not north");
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);

  return true;
}

bool test_game_equal() {
  shape s[DEFAULT_SIZE * DEFAULT_SIZE];
  direction d[DEFAULT_SIZE * DEFAULT_SIZE];

  for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    s[i] = rand() % NB_SHAPES;
    d[i] = rand() % NB_DIRS;
  }

  game g1 = game_new(s, d);
  game g2 = game_copy(g1);
  bool tester = game_equal(g1, g2, false); // two equal games
  if (tester != true) {
    printf("can't detect when true");
    game_delete(g1);
    game_delete(g2);
    return false;
  }

  game_play_move(g1, 0, 0, 1);
  tester = game_equal(g1, g2,
                      false); // two equal games except the orientation of 0,0
  if (tester != false) {
    printf("can't detect difference on case 0,0");
    game_delete(g1);
    game_delete(g2);
    return false;
  }

  tester = game_equal(
      g1, g2,
      true); // same two games but ignoring orientation so should be true;
  if (tester != true) {
    printf("issue with ignoring orientation");
    game_delete(g1);
    game_delete(g2);
    return false;
  }

  shape s2[DEFAULT_SIZE * DEFAULT_SIZE];
  direction d2[DEFAULT_SIZE * DEFAULT_SIZE];

  for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    s[i] = rand() % (NB_SHAPES - 1);
    d[i] = rand() % (NB_DIRS - 1);
    s2[i] = NB_SHAPES - 1;
    d2[i] = NB_DIRS - 1;
  }
  // testing the case where 2 games are completely different s and d exclude
  // the last element of shape and direction respectively, s2 and d2 include
  // only that one excluded element.
  game_delete(g1);
  game_delete(g2);
  g1 = game_new(s, d);
  g2 = game_new(s2, d2);
  if ((game_equal(g1, g2, true) != false) ||
      (game_equal(g1, g2, false) != false)) {
    game_delete(g1);
    game_delete(g2);
    return false;
  }

  game_delete(g2);
  g2 = game_new(s2, d); // to make sure it's not just checking the direction
                        // when ignore direction is false
  if (game_equal(g1, g2, false) != false) {
    game_delete(g1);
    game_delete(g2);
    return false;
  }

  game_delete(g1);
  game_delete(g2);
  return true;
}

bool test_game_get_piece_shape() {
  game g = game_new_empty();

  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY) {
        return false;
      }
      shape rand_shape = rand() % NB_SHAPES;
      game_set_piece_shape(g, i, j, rand_shape);
      if (game_get_piece_shape(g, i, j) != rand_shape) {
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);
  return true;
}

bool test_game_play_move() {
  int size = DEFAULT_SIZE * DEFAULT_SIZE;
  shape sizes[size];
  direction directions[size];
  for (int i = 0; i < size; i++) {
    sizes[i] = rand() % NB_SHAPES;
    directions[i] = rand() % NB_DIRS;
  }

  game g = game_new(sizes, directions);

  int num = 0;
  direction prev = 0;

  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      num = rand() % NB_DIRS;
      prev = game_get_piece_orientation(g, i, j);

      game_play_move(g, i, j, num);
      direction n = num;
      if (game_get_piece_orientation(g, i, j) !=
          (prev + n) % NB_DIRS) { // checking that the move played is the one
        // we asked for

        return false;
      }

      num = -1 * num;
      game_play_move(
          g, i, j,
          num); // applying the opposite of the move we just played so we
                // should be back to what it was before we did anything

      if (game_get_piece_orientation(g, i, j) != prev) {
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);
  return true;
}

bool test_game_shuffle_orientation() { // cant find the bug
  shape s[DEFAULT_SIZE * DEFAULT_SIZE];
  direction d[DEFAULT_SIZE * DEFAULT_SIZE];
  for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    s[i] = rand() % NB_SHAPES;
    d[i] = rand() % NB_DIRS;
  }

  game g2 = game_new(s, d);
  game g3 = game_copy(g2);
  game g4 = game_copy(g2);
  game_shuffle_orientation(g3);
  game_shuffle_orientation(g4);

  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      direction dir = game_get_piece_orientation(g3, i, j);
      if ((dir > NB_DIRS - 1) ||
          (dir < 0)) { // checking that shuffle orientation set the directions
        // to a valid direction;
        game_delete(g2);
        game_delete(g3);
        game_delete(g4);
        return false;
      }
    }
  }

  if (!game_equal(g2, g3,
                  true)) { // making sure that shuffle didn't change any shapes
    game_delete(g2);
    game_delete(g3);
    game_delete(g4);
    return false;
  }

  if (game_equal(g2, g3,
                 false)) { // checking that shuffle changed the orientations
    game_delete(g2);
    game_delete(g3);
    game_delete(g4);
    return false;
  }
  if (game_equal(g3, g4, false)) {
    game_delete(g2);
    game_delete(g3);
    game_delete(g4);
    return false;
  }

  game_delete(g2);
  game_delete(g3);
  game_delete(g4);
  return true;
}

bool test_game_default_solution() {
  game def = game_default();
  game sol = game_default_solution();
  if (sol == NULL) {
    game_delete(def);
    game_delete(sol);
    return false;
  }
  if (!game_equal(def, sol,
                  true)) { // the default game and its solution should be equal
    // when orientation is ignored
    game_delete(def);
    game_delete(sol);
    return false;
  }
  if (!game_won(sol)) { // the default solution is a solution
    game_delete(def);
    game_delete(sol);
    return false;
  }
  game_delete(def);
  game_delete(sol);
  return true;
}

bool test_game_is_well_paired() { // cant find the bug
  shape s[DEFAULT_SIZE * DEFAULT_SIZE];
  direction d[DEFAULT_SIZE * DEFAULT_SIZE];
  for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    s[i] = rand() % NB_SHAPES;
    d[i] = rand() % NB_DIRS;
  }
  game g = game_new(s, d);
  bool tester = true;
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      tester = tester && ((game_check_edge(g, i, j, 0) != 1) &&
                          (game_check_edge(g, i, j, 1) != 1) &&
                          (game_check_edge(g, i, j, 2) != 1) &&
                          (game_check_edge(g, i, j, 3) != 1));
    }
  } // manually checking if a random game is well paired to compare with
    // game_is_well_paired()

  if (game_is_well_paired(g) != tester) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  g = game_new_empty();
  if (!game_is_well_paired(g)) {
    return false;
  }
  game_delete(g);
  g = game_default_solution();
  if (!game_is_well_paired(g)) {
    return false;
  }
  game_delete(g);
  g = game_default();
  if (game_is_well_paired(g)) {
    return false;
  }
  game_delete(g);
  return true;
}

bool test_game_undo() {
  game g = game_default();
  shape s = game_get_piece_shape(g, 0, 0);
  direction d = game_get_piece_orientation(g, 0, 0);
  game_play_move(g, 0, 0, 2);
  game_undo(g);
  bool result_undo = ((s == game_get_piece_shape(g, 0, 0)) &&
                      d == game_get_piece_orientation(g, 0, 0));

  game_delete(g);
  bool undo_nohist;
  game g2 = game_default();
  game_reset_orientation(g2);
  game g3 = game_copy(g2);
  game_undo(g2);
  undo_nohist = game_equal(g2, g3, false); // comparing the result of game_undo on a game
                                          // with no history before and after
  game_delete(g2);
  game_delete(g3);
  return result_undo && undo_nohist;
}

bool test_game_redo() {
  game g = game_default();
  shape s = game_get_piece_shape(g, 0, 0);
  direction d = game_get_piece_orientation(g, 0, 0);
  game_play_move(g, 0, 0, 2);
  game_undo(g);
  game_redo(g);
  
  bool result_redo = ((s == game_get_piece_shape(g, 0, 0)) &&
                      (d + 2) % 4 == game_get_piece_orientation(g, 0, 0));
  game_delete(g);
  return result_redo;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    return EXIT_FAILURE;
  }
  bool ok = false;

  if (strcmp("dummy", argv[1]) == 0) {
    ok = test_dummy();
  } else if (strcmp("game_new_empty", argv[1]) == 0) {
    ok = test_game_new_empty();
  } else if (strcmp("game_equal", argv[1]) == 0) {
    ok = test_game_equal();
  } else if (strcmp("game_get_piece_shape", argv[1]) == 0) {
    ok = test_game_get_piece_shape();
  } else if (strcmp("game_play_move", argv[1]) == 0) {
    ok = test_game_play_move();
  } else if (strcmp("game_shuffle_orientation", argv[1]) == 0) {
    ok = test_game_shuffle_orientation();
  } else if (strcmp("game_default_solution", argv[1]) == 0) {
    ok = test_game_default_solution();
  } else if (strcmp("game_is_well_paired", argv[1]) == 0) {
    ok = test_game_is_well_paired();
  } else if (strcmp("game_undo", argv[1]) == 0) {
    ok = test_game_undo();
  } else if (strcmp("game_redo", argv[1]) == 0) {
    ok = test_game_redo();
  }

  else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
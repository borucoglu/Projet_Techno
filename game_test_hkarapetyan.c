#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int test_dummy() { return EXIT_SUCCESS; }

bool test_game_print() {
  game g = game_default();
  printf("Rows est %u, Cols est %u\n", game_nb_rows(g), game_nb_cols(g));
  game_print(g);
  game_delete(g);
  return true;
}

bool test_game_delete_null() {
  game g = NULL;
  game_delete(g);
  return true;
}

bool test_game_delete() {
  game g1 = game_default();
  game g2 = game_copy(g1);
  game_delete(g1);
  game_delete(g2);
  return true;
}

bool test_game_won_lose() {
  game g1 = game_default();
  game g2 = game_default_solution();
  bool test1 = game_won(g1);
  bool test2 = game_won(g2);
  game_delete(g1);
  game_delete(g2);
  return !test1 && test2;
}

bool test_game_won() {
  // non connected game
  shape shapes[5 * 5] = {SEGMENT, SEGMENT, SEGMENT, EMPTY,   EMPTY,
                         EMPTY,   SEGMENT, SEGMENT, SEGMENT, EMPTY,
                         EMPTY,   EMPTY,   SEGMENT, EMPTY,   EMPTY,
                         EMPTY,   EMPTY,   SEGMENT, SEGMENT, CORNER,
                         EMPTY,   EMPTY,   EMPTY,   EMPTY,   EMPTY};
  direction orientations[5 * 5] = {
      EAST,  EAST,  EAST,  NORTH, NORTH, NORTH, EAST,  EAST,  EAST,
      NORTH, NORTH, NORTH, EAST,  NORTH, NORTH, NORTH, NORTH, SOUTH,
      WEST,  NORTH, NORTH, NORTH, NORTH, NORTH, NORTH};
  game g = game_new(shapes, orientations);
  bool test = game_won(g);
  game_delete(g);
  return !test;
}

bool test_game_won_empty() {
  game g1 = game_new_empty();
  game g2 = game_new_empty();
  game_set_piece_shape(g1, 2, 2, CORNER);
  game_set_piece_orientation(g1, 2, 2, WEST);
  game g3 = game_copy(g1);
  // empty game not won
  bool test1 = game_won(g1);
  // only one shape means game won
  bool test2 = game_won(g2);
  bool test3 = game_won(g3);
  game_delete(g1);
  game_delete(g2);
  game_delete(g3);
  return !test1 && test2 && !test3;
}

bool test_game_set_piece_shape(void) {
  // sets piece and checks
  game g = game_new_empty();
  shape newShape = CORNER;
  game_set_piece_shape(g, 0, 0, newShape);
  bool test = true;
  if (game_get_piece_shape(g, 0, 0) != newShape) {
    game_delete(g);
    test = false;
  }
  game_delete(g);
  return test;
}

bool test_game_set_piece_shape_empty(void) {
  // same as previous test but for empty
  game g = game_new_empty();
  game_set_piece_shape(g, 0, 0, EMPTY);
  bool test = true;
  if (game_get_piece_shape(g, 0, 0) != EMPTY) {
    game_delete(g);
    test = false;
  }
  game_delete(g);
  return test;
}

bool test_game_new_with_valid_parametres() {
  // creates new game and then checks every cell to make sure its what we set it
  int size = DEFAULT_SIZE * DEFAULT_SIZE;
  shape shapes[size];
  direction orientations[size];

  for (int i = 0; i < size; i++) {
    shapes[i] = SEGMENT;
    orientations[i] = EAST;
  }

  game g = game_new(shapes, orientations);
  if (!g)
    return false;
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g, i, j) != shapes[i] ||
          game_get_piece_orientation(g, i, j) != orientations[i]) {
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);
  return true;
}

bool test_game_new_with_both_null_parametres() {
  // NULL parameters create empty game
  game g = game_new(NULL, NULL);
  if (!g)
    return false;
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY ||
          game_get_piece_orientation(g, i, j) != NORTH) {
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);
  return true;
}

bool test_game_new_with_null_orientation() {
  // NULL orientation leads to NORTH for every cell
  int size = DEFAULT_SIZE * DEFAULT_SIZE;
  shape shapes[size];

  for (int i = 0; i < size; i++) {
    shapes[i] = CORNER;
  }

  game g = game_new(shapes, NULL);
  if (!g)
    return false;
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g, i, j) != shapes[i] ||
          game_get_piece_orientation(g, i, j) != NORTH) {
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);
  return true;
}

bool test_game_new_with_null_shape() {
  int size = DEFAULT_SIZE * DEFAULT_SIZE;
  direction orientations[size];

  for (int i = 0; i < size; i++) {
    orientations[i] = WEST;
  }

  game g = game_new(NULL, orientations);
  if (!g)
    return false;
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY ||
          game_get_piece_orientation(g, i, j) != orientations[i]) {
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);
  return true;
}

bool test_game_get_adjacent_squares_valid() {
  game g = game_default();
  uint i = 2;
  uint j = 2;
  uint i_next, j_next;
  bool testNorth = game_get_ajacent_square(g, i, j, NORTH, &i_next, &j_next);
  if (i_next != 1 && j_next != 2) {
    return false;
  }
  bool testSouth = game_get_ajacent_square(g, i, j, SOUTH, &i_next, &j_next);
  if (i_next != 3 && j_next != 2) {
    return false;
  }
  bool testEast = game_get_ajacent_square(g, i, j, EAST, &i_next, &j_next);
  if (i_next != 2 && j_next != 3) {
    return false;
  }
  bool testWest = game_get_ajacent_square(g, i, j, WEST, &i_next, &j_next);
  if (i_next != 2 && j_next != 1) {
    return false;
  }
  game_delete(g);
  return testNorth && testSouth && testEast && testWest;
}

bool test_game_get_adjacent_square_north() {
  game g = game_default();
  uint i = 0;
  uint j = 2;
  uint i_next, j_next;
  bool test = game_get_ajacent_square(g, i, j, NORTH, &i_next, &j_next);
  game_delete(g);
  return !test;
}

bool test_game_get_adjacent_square_south() {
  game g = game_default();
  uint i = DEFAULT_SIZE - 1;
  uint j = 2;
  uint i_next, j_next;
  bool test = game_get_ajacent_square(g, i, j, SOUTH, &i_next, &j_next);
  game_delete(g);
  return !test;
}

bool test_game_get_adjacent_square_east() {
  game g = game_default();
  uint i = 2;
  uint j = DEFAULT_SIZE - 1;
  uint i_next, j_next;
  bool test = game_get_ajacent_square(g, i, j, EAST, &i_next, &j_next);
  game_delete(g);
  return !test;
}

bool test_game_get_adjacent_square_west() {
  game g = game_default();
  uint i = 2;
  uint j = 0;
  uint i_next, j_next;
  bool test = game_get_ajacent_square(g, i, j, WEST, &i_next, &j_next);
  game_delete(g);
  return !test;
}

bool test_game_get_adjacent_squares_valid_wrapping() {
  // same as previous but accounts for wrapping
  shape tabs2[24];
  for (int i = 0; i < 24; i++) {
    shape s = rand() % NB_SHAPES;
    tabs2[i] = s;
  }
  direction tabd2[24];
  for (int i = 0; i < 24; i++) {
    direction d = rand() % NB_DIRS;
    tabd2[i] = d;
  }
  game g = game_new_ext(3, 8, tabs2, tabd2, true);

  uint i_next, j_next;
  bool testNormal = game_get_ajacent_square(g, 2, 2, NORTH, &i_next, &j_next);
  if (i_next != 1 || j_next != 2) {
    return false;
  }
  bool testNorth = game_get_ajacent_square(g, 0, 2, NORTH, &i_next, &j_next);
  if (i_next != 2 || j_next != 2) {
    return false;
  }
  bool testSouth = game_get_ajacent_square(g, 2, 3, SOUTH, &i_next, &j_next);
  if (i_next != 0 || j_next != 3) {
    return false;
  }
  bool testEast = game_get_ajacent_square(g, 1, 0, WEST, &i_next, &j_next);
  if (i_next != 1 || j_next != 7) {
    return false;
  }
  bool testWest = game_get_ajacent_square(g, 2, 7, EAST, &i_next, &j_next);
  if (i_next != 2 || j_next != 0) {
    return false;
  }
  game_delete(g);
  return testNormal && testNorth && testSouth && testEast && testWest;
}

bool test_conected(void) {
  // creating a non connected game and a connected game and checking
  game g = game_new_empty();
  if (game_is_connected(g) != true) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  game g2 = game_new_empty();
  game_set_piece_shape(g2, 0, 0, ENDPOINT);
  game_set_piece_orientation(g2, 0, 0, EAST);
  game_set_piece_shape(g2, 0, 1, ENDPOINT);
  game_set_piece_orientation(g2, 0, 1, WEST);

  game_set_piece_shape(g2, 0, 3, ENDPOINT);
  game_set_piece_orientation(g2, 0, 3, EAST);
  game_set_piece_shape(g2, 0, 4, ENDPOINT);
  game_set_piece_orientation(g2, 0, 4, WEST);

  if (game_is_connected(g2) != false) {
    game_delete(g2);
    return false;
  }
  game_delete(g2);
  return true;
}

bool test_game_is_connected() {
  // Game default
  game g1 = game_default();
  bool test1 = game_is_connected(g1);
  game_delete(g1);

  // Game default solution
  game g2 = game_default_solution();
  bool test2 = game_is_connected(g2);
  game_delete(g2);

  // Game default solution 2 empty
  game g3 = game_default_solution();
  game_set_piece_shape(g3, 2, 2, EMPTY);
  game_set_piece_shape(g3, 2, 3, EMPTY);
  bool test3 = game_is_connected(g3);
  game_delete(g3);

  // Game New Empty
  game g4 = game_new_empty();
  bool test4 = game_is_connected(g4);
  game_delete(g4);

  return !test1 && test2 && !test3 && test4;
}

bool test_game_is_wrapping() {
  game g_no_wrap = game_default();

  shape tabs2[24];
  // creating table full of random shapes and directions
  for (int i = 0; i < 24; i++) {
    shape s = rand() % NB_SHAPES;
    tabs2[i] = s;
  }
  direction tabd2[24];
  for (int i = 0; i < 24; i++) {
    direction d = rand() % NB_DIRS;
    tabs2[i] = d;
  }
  game g_wrap = game_new_ext(3, 8, tabs2, tabd2, true);
  // verifying wrapping for game that wraps and one that doesn't
  bool result = !game_is_wrapping(g_no_wrap) && game_is_wrapping(g_wrap);
  game_delete(g_no_wrap);
  game_delete(g_wrap);
  return result;
}

void usage(int argc, char *argv[]) {
  fprintf(stderr, "Usage : %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
  if (argc == 1) {
    usage(argc, argv);
  }

  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0) {
    if (argc == 2) {
      ok = true;
    } else {
      ok = test_dummy();
    }
  } else if (strcmp("delete", argv[1]) == 0) {
    ok = test_game_delete();
  } else if (strcmp("delete_null", argv[1]) == 0) {
    ok = test_game_delete_null();
  } else if (strcmp("print", argv[1]) == 0) {
    ok = test_game_print();
  } else if (strcmp("won_lose", argv[1]) == 0) {
    ok = test_game_won_lose();
  } else if (strcmp("won", argv[1]) == 0) {
    ok = test_game_won();
  } else if (strcmp("won_empty", argv[1]) == 0) {
    ok = test_game_won_empty();
  } else if (strcmp("set_shape", argv[1]) == 0) {
    ok = test_game_set_piece_shape();
  } else if (strcmp("set_shape_empty", argv[1]) == 0) {
    ok = test_game_set_piece_shape_empty();
  } else if (strcmp("new_valid", argv[1]) == 0) {
    ok = test_game_new_with_valid_parametres();
  } else if (strcmp("new_both_null", argv[1]) == 0) {
    ok = test_game_new_with_both_null_parametres();
  } else if (strcmp("new_shape_null", argv[1]) == 0) {
    ok = test_game_new_with_null_shape();
  } else if (strcmp("new_orientation_null", argv[1]) == 0) {
    ok = test_game_new_with_null_orientation();
  } else if (strcmp("get_adjacent_squares_valid", argv[1]) == 0) {
    ok = test_game_get_adjacent_square_north();
  } else if (strcmp("get_adjacent_square_north", argv[1]) == 0) {
    ok = test_game_get_adjacent_square_south();
  } else if (strcmp("get_adjacent_square_south", argv[1]) == 0) {
    ok = test_game_get_adjacent_square_east();
  } else if (strcmp("get_adjacent_square_east", argv[1]) == 0) {
    ok = test_game_get_adjacent_square_west();
  } else if (strcmp("get_adjacent_square_west", argv[1]) == 0) {
    ok = test_game_get_adjacent_squares_valid();
  } else if (strcmp("get_adjacent_square_wrapping", argv[1]) == 0) {
    ok = test_game_get_adjacent_squares_valid_wrapping();
  } else if (strcmp("is_connected", argv[1]) == 0) {
    ok = test_game_is_connected();
  } else if (strcmp("connected", argv[1]) == 0) {
    ok = test_conected();
  } else if (strcmp("wrapping", argv[1]) == 0) {
    ok = test_game_is_wrapping();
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

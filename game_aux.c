#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_caractere(shape s, direction d) {
  // switch cases for every possible combination of shape and direction
  switch (s) {
  case EMPTY:
    printf("  ");
    break;
  case ENDPOINT:
    switch (d) {
    case NORTH:
      printf("^ ");
      break;
    case EAST:
      printf("> ");
      break;
    case SOUTH:
      printf("v ");
      break;
    case WEST:
      printf("< ");
      break;
    default:
      break;
    }
    break;
  case SEGMENT:
    switch (d) {
    case NORTH:
      printf("| ");
      break;
    case EAST:
      printf("- ");
      break;
    case SOUTH:
      printf("| ");
      break;
    case WEST:
      printf("- ");
      break;
    default:
      break;
    }
    break;
  case CORNER:
    switch (d) {
    case NORTH:
      printf("└ ");
      break;
    case EAST:
      printf("┌ ");
      break;
    case SOUTH:
      printf("┐ ");
      break;
    case WEST:
      printf("┘ ");
      break;
    default:
      break;
    }
    break;
  case TEE:
    switch (d) {
    case NORTH:
      printf("┴ ");
      break;
    case EAST:
      printf("├ ");
      break;
    case SOUTH:
      printf("┬ ");
      break;
    case WEST:
      printf("┤ ");
      break;
    default:
      break;
    }
    break;
  case CROSS:
    printf("+ ");
  default:
    break;
  }
}

void game_print(cgame g) {
  if (!g)
    return;
  for (int i = 0; i < g->nb_rows + 3; i++) {
    (i >= 3) ? printf("%d ", i - 3) : printf(" ");
  }
  printf("\n");
  for (int i = 0; i < g->nb_rows + 3; i++) {
    (i >= 3) ? printf("--") : printf(" ");
  }
  printf("\n");
  // game print
  // start of main part of function
  for (int i = 0; i < g->nb_rows; i++) {
    printf("%d |", i);
    for (int j = 0; j < g->nb_cols; j++) {
      shape s = game_get_piece_shape(g, i, j);
      direction d = game_get_piece_orientation(g, i, j);
      print_caractere(s, d);
    }
    printf("|\n");
  }
  // end of main part
  for (int i = 0; i < g->nb_rows + 3; i++) {
    (i >= 3) ? printf("--") : printf(" ");
  }
  printf("\n");
}

game game_default(void) {
  // default game shapes and directions
  shape expected_shapes[DEFAULT_SIZE * DEFAULT_SIZE] = {
      CORNER,  ENDPOINT, ENDPOINT, CORNER,   ENDPOINT, TEE,     TEE,
      TEE,     TEE,      TEE,      ENDPOINT, ENDPOINT, TEE,     ENDPOINT,
      SEGMENT, ENDPOINT, TEE,      TEE,      CORNER,   SEGMENT, ENDPOINT,
      TEE,     ENDPOINT, ENDPOINT, ENDPOINT};

  direction expected_directions[DEFAULT_SIZE * DEFAULT_SIZE] = {
      WEST, NORTH, WEST,  NORTH, SOUTH, SOUTH, WEST,  NORTH, EAST,
      EAST, EAST,  NORTH, WEST,  WEST,  EAST,  SOUTH, SOUTH, NORTH,
      WEST, NORTH, EAST,  WEST,  SOUTH, EAST,  SOUTH};
  game g = game_new(expected_shapes, expected_directions);
  if (!g)
    return NULL;
  return g;
}

game game_default_solution(void) {
  // default solution shapes and directions
  shape s[DEFAULT_SIZE * DEFAULT_SIZE] = {
      CORNER,  ENDPOINT, ENDPOINT, CORNER,   ENDPOINT, TEE,     TEE,
      TEE,     TEE,      TEE,      ENDPOINT, ENDPOINT, TEE,     ENDPOINT,
      SEGMENT, ENDPOINT, TEE,      TEE,      CORNER,   SEGMENT, ENDPOINT,
      TEE,     ENDPOINT, ENDPOINT, ENDPOINT};
  direction o[DEFAULT_SIZE * DEFAULT_SIZE] = {
      EAST,  WEST,  EAST,  SOUTH, SOUTH, EAST,  SOUTH, SOUTH, NORTH,
      WEST,  NORTH, NORTH, EAST,  WEST,  NORTH, EAST,  SOUTH, NORTH,
      SOUTH, NORTH, EAST,  NORTH, WEST,  NORTH, NORTH};

  return game_new(s, o);
};

static bool get_adj_no_wrap(cgame g, uint i, uint j, direction d, uint *pi_next,
                            uint *pj_next) {
  // switch cases for all possible directions
  // for each direction:
  // first - check edge case (if on edge then no adjacent)
  // second - calculate edge by moving in direction d by one (i for north or
  // south and j for east or west)
  switch (d) {
  case NORTH:
    if (i == 0) {
      return false;
    }
    *pi_next = i - 1;
    *pj_next = j;
    break;
  case SOUTH:
    if (i == g->nb_rows - 1) {
      return false;
    }
    *pi_next = i + 1;
    *pj_next = j;
    break;
  case WEST:
    if (j == 0) {
      return false;
    }
    *pi_next = i;
    *pj_next = j - 1;
    break;
  case EAST:
    if (j == g->nb_cols - 1) {
      return false;
    }
    *pi_next = i;
    *pj_next = j + 1;
    break;
  default:
    break;
  }
  if (*pi_next < 0 || *pi_next > g->nb_rows || *pj_next < 0 ||
      *pj_next > g->nb_cols) {
    fprintf(stderr, "Square is outside the grid");
    return false;
  }
  return true;
};

static bool get_adj_wrap(cgame g, uint i, uint j, direction d, uint *pi_next,
                         uint *pj_next) {
  // switch cases for all possible directions
  // for each direction:
  // first - check edge case (if on edge then wrap around for adjacent cell)
  // second - calculate edge by moving in direction d by one (i for north or
  // south and j for east or west)
  switch (d) {
  case NORTH:
    if (i == 0) {
      *pi_next = g->nb_rows - 1;
    } else {
      *pi_next = i - 1;
    }
    *pj_next = j;
    break;
  case EAST:
    *pi_next = i;
    *pj_next = (j + 1) % g->nb_cols;
    break;
  case SOUTH:
    *pi_next = (i + 1) % g->nb_rows;
    *pj_next = j;
    break;
  case WEST:
    if (j == 0) {
      *pj_next = g->nb_cols - 1;
    } else {
      *pj_next = j - 1;
    }
    *pi_next = i;
    break;
  default:
    break;
  }
  return true;
}

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d,
                             uint *pi_next, uint *pj_next) {
  // testing incorrect inputs
  if (!g || !pi_next || !pj_next || i >= g->nb_rows || j >= g->nb_cols)
    return false;
  if (g->wrapping) {
    return get_adj_wrap(g, i, j, d, pi_next, pj_next);
  }
  return get_adj_no_wrap(g, i, j, d, pi_next, pj_next);
};

bool game_has_half_edge(cgame g, uint i, uint j, direction d) {
  if (!g)
    return NULL;
  shape shape = game_get_piece_shape(g, i, j);
  direction orientation = game_get_piece_orientation(g, i, j);

  /* Case SEGMENT */
  if (shape == SEGMENT) {
    if ((orientation == NORTH || orientation == SOUTH) &&
        (d == NORTH || d == SOUTH)) {
      return true;
    }
    if ((orientation == EAST || orientation == WEST) &&
        (d == EAST || d == WEST)) {
      return true;
    }
    return false;
  }

  /* Case ENDPOINT */
  if (shape == ENDPOINT) {
    return orientation == d;
  }

  /* Case CORNER */
  if (shape == CORNER) {
    if ((orientation == NORTH && (d == NORTH || d == EAST)) ||
        (orientation == SOUTH && (d == SOUTH || d == WEST)) ||
        (orientation == EAST && (d == SOUTH || d == EAST)) ||
        (orientation == WEST && (d == WEST || d == NORTH))) {
      return true;
    }
    return false;
  }

  /* Case TEE */
  if (shape == TEE) {
    if ((orientation == NORTH && (d == NORTH || d == EAST || d == WEST)) ||
        (orientation == SOUTH && (d == SOUTH || d == EAST || d == WEST)) ||
        (orientation == EAST && (d == EAST || d == NORTH || d == SOUTH)) ||
        (orientation == WEST && (d == WEST || d == NORTH || d == SOUTH))) {
      return true;
    }
    return false;
  }
  /*Case CROSS*/
  if (shape == CROSS) {
    return true;
  }
  /* Case EMPTY */
  if (shape == EMPTY) {
    return false;
  }

  return false;
}

static edge_status game_check_edge_no_wrap(cgame g, uint i, uint j,
                                           direction d) {
  if (d == NORTH) {
    // checking the half edge from current cell to the the cell in direction d
    bool status1 = game_has_half_edge(g, i, j, NORTH);
    // accomodating for edge case (first row)
    if (i == 0) {
      return status1 ? MISMATCH : NOEDGE;
    }
    // checkin reverse edge from adjacent cell to current cell
    bool status2 = game_has_half_edge(g, i - 1, j, SOUTH);
    if (status1 && status2) {
      // both half edges means match
      return MATCH;
    } else if (status1 || status2) {
      // one half edge means mismatch
      return MISMATCH;
    } else {
      // no half edges means no edge
      return NOEDGE;
    }
  }
  // same thing for each direction
  if (d == SOUTH) {
    bool status1 = game_has_half_edge(g, i, j, SOUTH);
    // edge case (last row)
    if (i == g->nb_rows - 1) {
      return status1 ? MISMATCH : NOEDGE;
    }
    bool status2 = game_has_half_edge(g, i + 1, j, NORTH);
    if (status1 && status2) {
      return MATCH;
    } else if (status1 || status2) {
      return MISMATCH;
    } else {
      return NOEDGE;
    }
  }
  if (d == WEST) {
    bool status1 = game_has_half_edge(g, i, j, WEST);
    // edge case (first column)
    if (j == 0) {
      return status1 ? MISMATCH : NOEDGE;
    }
    bool status2 = game_has_half_edge(g, i, j - 1, EAST);
    if (status1 && status2) {
      return MATCH;
    } else if (status1 || status2) {
      return MISMATCH;
    } else {
      return NOEDGE;
    }
  }
  if (d == EAST) {
    bool status1 = game_has_half_edge(g, i, j, EAST);
    // edge case (eastern most column)
    if (j == g->nb_cols - 1) {
      return status1 ? MISMATCH : NOEDGE;
    }
    bool status2 = game_has_half_edge(g, i, j + 1, WEST);
    if (status1 && status2) {
      return MATCH;
    } else if (status1 || status2) {
      return MISMATCH;
    } else {
      return NOEDGE;
    }
  }
  return NOEDGE;
}

static edge_status game_check_edge_wrap(cgame g, uint i, uint j, direction d) {
  if (d == NORTH) {
    // checking the half edge from current cell to the the cell in direction d
    bool status1 = game_has_half_edge(g, i, j, NORTH);
    // checking the match in inverse direction
    bool status2 =
        game_has_half_edge(g, (i - 1 + g->nb_rows) % g->nb_rows, j, SOUTH);
    if (status1 && status2) {
      // if both sides have half edge we have a match
      return MATCH;
    } else if (status1 || status2) {
      // only one match means mismatch
      return MISMATCH;
    } else {
      // no match means no edge
      return NOEDGE;
    }
  }
  // same thing for every direction
  if (d == SOUTH) {
    bool status1 = game_has_half_edge(g, i, j, SOUTH);
    bool status2 = game_has_half_edge(g, (i + 1) % g->nb_rows, j, NORTH);
    if (status1 && status2) {
      return MATCH;
    } else if (status1 || status2) {
      return MISMATCH;
    } else {
      return NOEDGE;
    }
  }
  if (d == WEST) {
    bool status1 = game_has_half_edge(g, i, j, WEST);
    bool status2 =
        game_has_half_edge(g, i, (j - 1 + g->nb_cols) % g->nb_cols, EAST);
    if (status1 && status2) {
      return MATCH;
    } else if (status1 || status2) {
      return MISMATCH;
    } else {
      return NOEDGE;
    }
  }
  if (d == EAST) {
    bool status1 = game_has_half_edge(g, i, j, EAST);
    bool status2 = game_has_half_edge(g, i, (j + 1) % g->nb_cols, WEST);
    if (status1 && status2) {
      return MATCH;
    } else if (status1 || status2) {
      return MISMATCH;
    } else {
      return NOEDGE;
    }
  }
  return NOEDGE;
}

edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
  if (!g)
    return MISMATCH;
  // using static functions to handle wrapping
  if (!game_is_wrapping(g)) {
    return game_check_edge_no_wrap(g, i, j, d);
  } else {
    return game_check_edge_wrap(g, i, j, d);
  }
}

bool game_is_well_paired(cgame g) {
  if (!g)
    return false;
  // boolean to check every possible match
  bool tester = true;
  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) {
      // checking that none of the edges has a mismatch and updating tester
      // accordingly
      tester = tester && ((game_check_edge(g, i, j, 0) != 1) &&
                          (game_check_edge(g, i, j, 1) != 1) &&
                          (game_check_edge(g, i, j, 2) != 1) &&
                          (game_check_edge(g, i, j, 3) != 1));
    }
  }

  return tester;
}

static void game_connected_rec(cgame g, bool tab[], int cell) {
  // recursively visit every possible cell starting from given cell set cell to
  // visited

  // set current cell to visited
  tab[cell] = true;

  // extracting line and column of the cell from its position in array
  int ligne = cell / g->nb_cols;
  int col = cell % g->nb_cols;

  // Nord
  // if not north edge, north_cell is the cell above current cell
  int north_cell =
      ligne > 0 ? cell - g->nb_cols
                : (g->wrapping ? cell + (g->nb_rows - 1) * g->nb_cols : -1);
  // else, if wrapping, north_cell is on bottom row, if not north cell is -1

  // if (north cell is valid, the current cell and north cell share an edge and,
  // north cell is not yet visited)
  if (north_cell >= 0 && game_check_edge(g, ligne, col, NORTH) == MATCH &&
      !tab[north_cell]) {

    game_connected_rec(g, tab, north_cell); // visit north cell
  }

  // Est
  // refer to commentary of north
  int east_cell = col < g->nb_cols - 1
                      ? cell + 1
                      : (g->wrapping ? cell - (g->nb_cols - 1) : -1);
  if (east_cell >= 0 && game_check_edge(g, ligne, col, EAST) == MATCH &&
      !tab[east_cell]) {
    game_connected_rec(g, tab, east_cell);
  }

  // Sud
  // refer to commentary of north
  int south_cell =
      ligne < g->nb_rows - 1
          ? cell + g->nb_cols
          : (g->wrapping ? cell - (g->nb_rows - 1) * g->nb_cols : -1);
  if (south_cell >= 0 && game_check_edge(g, ligne, col, SOUTH) == MATCH &&
      !tab[south_cell]) {
    game_connected_rec(g, tab, south_cell);
  }

  // Ouest
  // refer to commentary of north
  int west_cell =
      col > 0 ? cell - 1 : (g->wrapping ? cell + (g->nb_cols - 1) : -1);
  if (west_cell >= 0 && game_check_edge(g, ligne, col, WEST) == MATCH &&
      !tab[west_cell]) {
    game_connected_rec(g, tab, west_cell);
  }
}

bool game_is_connected(cgame g) {
  if (!g)
    return false;

  game aux =
      game_new_empty_ext(game_nb_rows(g), game_nb_cols(g), game_is_wrapping(g));
  if (game_equal(g, aux, true)) { // check if game is empty
    game_delete(aux);
    return true;
  }
  game_delete(aux);

  // table that we will use to check if we have visited every possible cell
  bool visited[g->nb_rows * g->nb_cols];
  // initialize visited to false for every cell
  memset(visited, 0, sizeof(visited));

  int cell = 0;
  // searching for non empty cell from where we can check if every possible cell
  // is connected
  while (cell < g->nb_rows * g->nb_cols &&
         game_get_piece_shape(g, cell / g->nb_cols, cell % g->nb_cols) ==
             EMPTY) {
    cell++;
  }

  game_connected_rec(g, visited, cell);
  // for loops to check that every non empty cell is visited
  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) {
      // if a cell isn't empty and not visited, game is not connected, return
      // false
      if (game_get_piece_shape(g, i, j) != EMPTY &&
          !visited[i * g->nb_cols + j]) {

        return false;
      }
    }
  }

  return true;
}

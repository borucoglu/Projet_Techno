#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "history.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static shape identify_shape_from_char(char theShape) {
  switch (theShape) {
  case 'E':
    return EMPTY;
  case 'N':
    return ENDPOINT;
  case 'S':
    return SEGMENT;
  case 'C':
    return CORNER;
  case 'T':
    return TEE;
  case 'X':
    return CROSS;
  default:
    printf("warning: shape unknown\n");
    return -1;
  }
}

static direction identify_direction_from_char(char theOrientation) {
  switch (theOrientation) {
  case 'N':
    return NORTH;
  case 'E':
    return EAST;
  case 'S':
    return SOUTH;
  case 'W':
    return WEST;
  default:
    printf("warning: invalid direction\n");
    return -1;
  }
}

game game_load(char *filename) {

  FILE *flux = fopen(filename, "r");
  int nb_rows;
  int nb_cols;
  int wrapping;
  int res = fscanf(flux, "%d %d %d", &nb_rows, &nb_cols, &wrapping);
  if (res < 0)
    perror("fscanf failed");
  fgetc(flux); // pour se debarasser de retour a la ligne

  shape shapes[nb_rows * nb_cols];
  direction orientations[nb_rows * nb_cols];

  for (int i = 0; i < nb_rows; i++) {
    for (int j = 0; j < nb_cols; j++) {
      shapes[i * nb_cols + j] = identify_shape_from_char(fgetc(flux));
      orientations[i * nb_cols + j] = identify_direction_from_char(fgetc(flux));
      fgetc(flux); // pour se debarasser de retour a la ligne ou d'espaces
    }
    fgetc(flux);
  }

  fclose(flux);
  return game_new_ext(nb_rows, nb_cols, shapes, orientations, wrapping);
}

static char identify_shape_from_game(shape theShape) {
  switch (theShape) {
  case EMPTY:
    return 'E';
  case ENDPOINT:
    return 'N';
  case SEGMENT:
    return 'S';
  case CORNER:
    return 'C';
  case TEE:
    return 'T';
  case CROSS:
    return 'X';
  default:
    printf("warning: shape unknown\n");
    return -1;
  }
}

static char identify_direction_from_game(direction theOrientation) {
  switch (theOrientation) {
  case NORTH:
    return 'N';
  case EAST:
    return 'E';
  case SOUTH:
    return 'S';
  case WEST:
    return 'W';
  default:
    printf("warning: invalid orientation\n");
    return -1;
  }
}

void game_save(cgame g, char *filename) {
  FILE *flux = fopen(filename, "w");
  int nb_rows = g->nb_rows;
  int nb_cols = g->nb_cols;
  int wrapping = g->wrapping;

  char theShape;
  char theOrientation;

  fprintf(flux, "%d %d %d\n", nb_rows, nb_cols, wrapping);
  for (int i = 0; i < nb_rows; i++) {
    for (int j = 0; j < nb_cols; j++) {
      theShape = identify_shape_from_game(game_get_piece_shape(g, i, j));
      theOrientation =
          identify_direction_from_game(game_get_piece_orientation(g, i, j));
      fprintf(flux, "%c%c ", theShape, theOrientation);
    }
    fprintf(flux, "\n");
  }
  fclose(flux);
}

// @copyright University of Bordeaux. All rights reserved, 2024.

/* ************************************************************************** */

/** @brief Hard-coding of pieces (shape & orientation) in an integer array.
 * @details The 4 least significant bits encode the presence of an half-edge in
 * the N-E-S-W directions (in that order). Thus, binary coding 1100 represents
 * the piece "└" (a corner in north orientation).
 */
static uint _code[NB_SHAPES][NB_DIRS] = {
    {0b0000, 0b0000, 0b0000, 0b0000}, // EMPTY {" ", " ", " ", " "}
    {0b1000, 0b0100, 0b0010, 0b0001}, // ENDPOINT {"^", ">", "v", "<"},
    {0b1010, 0b0101, 0b1010, 0b0101}, // SEGMENT {"|", "-", "|", "-"},
    {0b1100, 0b0110, 0b0011, 0b1001}, // CORNER {"└", "┌", "┐", "┘"}
    {0b1101, 0b1110, 0b0111, 0b1011}, // TEE {"┴", "├", "┬", "┤"}
    {0b1111, 0b1111, 0b1111, 0b1111}  // CROSS {"+", "+", "+", "+"}
};

/* ************************************************************************** */

/** encode a shape and an orientation into an integer code */
static uint _encode_shape(shape s, direction o) { return _code[s][o]; }

/* ************************************************************************** */

/** decode an integer code into a shape and an orientation */
static bool _decode_shape(uint code, shape *s, direction *o) {
  assert(code >= 0 && code < 16);
  assert(s);
  assert(o);
  for (int i = 0; i < NB_SHAPES; i++)
    for (int j = 0; j < NB_DIRS; j++)
      if (code == _code[i][j]) {
        *s = i;
        *o = j;
        return true;
      }
  return false;
}

/* ************************************************************************** */

/** add an half-edge in the direction d */
static void _add_half_edge(game g, uint i, uint j, direction d) {
  assert(g);
  assert(i < game_nb_rows(g));
  assert(j < game_nb_cols(g));
  assert(d < NB_DIRS);

  shape s = game_get_piece_shape(g, i, j);
  direction o = game_get_piece_orientation(g, i, j);
  uint code = _encode_shape(s, o);
  uint mask = 0b1000 >> d;    // mask with half-edge in the direction d
  assert((code & mask) == 0); // check there is no half-edge in the direction d
  uint newcode = code | mask; // add the half-edge in the direction d
  shape news;
  direction newo;
  bool ok = _decode_shape(newcode, &news, &newo);
  assert(ok);
  game_set_piece_shape(g, i, j, news);
  game_set_piece_orientation(g, i, j, newo);
}

/* ************************************************************************** */

#define OPPOSITE_DIR(d) ((d + 2) % NB_DIRS)

/* ************************************************************************** */

/**
 * @brief Add an edge between two adjacent squares.
 * @details This is done by modifying the pieces of the two adjacent squares.
 * More precisely, we add an half-edge to each adjacent square, so as to build
 * an edge between these two squares.
 * @param g the game
 * @param i row index
 * @param j column index
 * @param d the direction of the adjacent square
 * @pre @p g must be a valid pointer toward a game structure.
 * @pre @p i < game height
 * @pre @p j < game width
 * @return true if an edge can be added, false otherwise
 */
static bool _add_edge(game g, uint i, uint j, direction d) {
  assert(g);
  assert(i < game_nb_rows(g));
  assert(j < game_nb_cols(g));
  assert(d < NB_DIRS);

  uint nexti, nextj;
  bool next = game_get_ajacent_square(g, i, j, d, &nexti, &nextj);
  if (!next)
    return false;

  // check if the two half-edges are free
  bool he = game_has_half_edge(g, i, j, d);
  if (he)
    return false;
  bool next_he = game_has_half_edge(g, nexti, nextj, OPPOSITE_DIR(d));
  if (next_he)
    return false;

  _add_half_edge(g, i, j, d);
  _add_half_edge(g, nexti, nextj, OPPOSITE_DIR(d));

  return true;
}

static void _game_get_random_case(game g, uint *i, uint *j, uint *d) {
  *i = rand() % g->nb_rows;
  *j = rand() % g->nb_cols;
  if (!g->wrapping) {
    bool valid_dirs[NB_DIRS] = {true, true, true, true};

    if (*i == 0)
      valid_dirs[NORTH] = false;
    if (*i == g->nb_rows - 1)
      valid_dirs[SOUTH] = false;
    if (*j == 0)
      valid_dirs[WEST] = false;
    if (*j == g->nb_cols - 1)
      valid_dirs[EAST] = false;

    do {
      *d = rand() % NB_DIRS;
    } while (!valid_dirs[*d]);
  } else {
    *d = rand() % NB_DIRS;
  }
}

static uint conversion_to_index(uint nb_cols, uint i, uint j) {
  return i * nb_cols + j;
}

static void conversion_to_cordinates(uint index, uint nb_cols, uint *i,
                                     uint *j) {
  *i = index / nb_cols;
  *j = index % nb_cols;
}
static void _game_init_base(game g, uint i, uint j, direction d, uint *index) {
  game_set_piece_shape(g, i, j, ENDPOINT);
  game_set_piece_orientation(g, i, j, d);

  uint i_next, j_next;
  if (game_get_ajacent_square(g, i, j, d, &i_next, &j_next)) {
    game_set_piece_shape(g, i_next, j_next, ENDPOINT);
    game_set_piece_orientation(g, i_next, j_next, OPPOSITE_DIR(d));

    _add_edge(g, i, j, d);
  }
  *index = conversion_to_index(g->nb_cols, i_next, j_next);
}

static bool _game_is_complete(uint index, uint nb_rows, uint nb_cols,
                              uint nb_empty) {
  return index >= nb_rows * nb_cols - nb_empty;
}

// picks random direction from given cell to find an empty cell returns false if
// no empty cells
static bool _game_has_empty_adjacent(game g, uint i, uint j,
                                     uint *direction_empty) {
  uint i_next, j_next;
  direction empties[4];
  int nb_empty = 0;
  for (uint d = 0; d < NB_DIRS; d++) {
    if (game_get_ajacent_square(g, i, j, d, &i_next, &j_next)) {
      if (game_get_piece_shape(g, i_next, j_next) == EMPTY) {
        empties[nb_empty] = d;
        nb_empty++;
      }
    }
  }
  if (nb_empty == 0) {
    return false;
  }
  *direction_empty = empties[rand() % nb_empty];
  return true;
}

static bool is_valid_orientation(cgame g, uint i, uint j) {
  bool edge_mismatch_north = game_check_edge(g, i, j, NORTH) == MISMATCH;
  bool edge_mismatch_west = game_check_edge(g, i, j, WEST) == MISMATCH;
  bool egde_mismatch_total = edge_mismatch_north || edge_mismatch_west;
  bool edge_mismatch_south = game_check_edge(g, i, j, SOUTH) == MISMATCH;
  bool edge_mismatch_east = game_check_edge(g, i, j, EAST) == MISMATCH;

  bool no_wrapping_mismatch = (!game_is_wrapping(g) && egde_mismatch_total);
  bool wrapping_mismatch =
      (game_is_wrapping(g) && (i != 0) && (j != 0) && egde_mismatch_total);
  bool wrapping_mismatch_west =
      (game_is_wrapping(g) && (i == 0) && (j != 0) && edge_mismatch_west);
  bool wrapping_mismatch_north =
      (game_is_wrapping(g) && (i != 0) && (j == 0) && edge_mismatch_north);

  bool wrapping_mismatch_south =
      ((i == g->nb_rows - 1) && edge_mismatch_south);
  bool wrapping_mismatch_east =
      ((j == g->nb_cols - 1) && edge_mismatch_east);

  return !(no_wrapping_mismatch || wrapping_mismatch ||
           wrapping_mismatch_north || wrapping_mismatch_west ||
           wrapping_mismatch_south || wrapping_mismatch_east);
}

/* ************************************************************************** */

game game_random(uint nb_rows, uint nb_cols, bool wrapping, uint nb_empty,
                 uint nb_extra) {
  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  uint nb_case = nb_rows * nb_cols;

  if (nb_empty >= nb_case) {
    printf("Warning: game empty\n");
    return g;
  }

  if (nb_empty == nb_case - 1) {
    printf("Warning: game contains 1 square, we can't win\n");
    game_set_piece_shape(g, rand() % nb_rows, rand() % nb_cols, ENDPOINT);
    return g;
  }

  int visited[nb_case];
  memset(visited, -1, sizeof(visited));
  int nb_visited = 0;

  uint i, j, d;
  _game_get_random_case(g, &i, &j, &d);
  uint adj_index;

  _game_init_base(g, i, j, d, &adj_index);
  visited[0] = conversion_to_index(nb_cols, i, j);

  visited[1] = adj_index;
  nb_visited = 2;
  // no need for this static function, simply faster to do the comparison
  while (!_game_is_complete(nb_visited, nb_rows, nb_cols, nb_empty)) {

    uint random_case = rand() % nb_visited;
    uint random_i, random_j;
    conversion_to_cordinates(visited[random_case], nb_cols, &random_i,
                             &random_j);

    uint d_empty;
    if (_game_has_empty_adjacent(g, random_i, random_j, &d_empty)) {
      uint adjacent_i, adjacent_j;
      game_get_ajacent_square(g, random_i, random_j, d_empty, &adjacent_i,
                              &adjacent_j);
      uint adj_index = conversion_to_index(nb_cols, adjacent_i, adjacent_j);

      visited[nb_visited] = adj_index;
      nb_visited += 1;

      _add_edge(g, random_i, random_j, d_empty);
    }
  }
  if (nb_extra != 0) {
    for (int i = 0; i < nb_extra; i++) {
      uint rand_i, rand_j, direction;
      uint adj_rand_i, adj_rand_j;
      bool tester;
      int max = 100;
      int j = 0;
      do {
        _game_get_random_case(g, &rand_i, &rand_j, &direction);
        tester = game_get_ajacent_square(g, rand_i, rand_j, direction,
                                         &adj_rand_i, &adj_rand_j);
        j++;
      } while ((game_check_edge(g, rand_i, rand_j, direction) != NOEDGE ||
                game_get_piece_shape(g, rand_i, rand_j) == EMPTY || !tester ||
                game_get_piece_shape(g, adj_rand_i, adj_rand_j) == EMPTY) &&
               j < max);
      _add_edge(g, rand_i, rand_j, direction);
    }
  }
  return g;
}
static bool check_last_piece(cgame g) {
  for (uint d = 0; d < 4; d++) {
    if (game_check_edge(g, g->nb_rows - 1, g->nb_cols - 1, d) == MISMATCH) {
      return false;
    }
  }
  return true;
}

static bool game_is_well_paired2(cgame g) {
  if (!g)
    return false;
  // boolean to check every possible match
  bool tester = true;
  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) {
      // checking that none of the edges has a mismatch and updating tester
      // accordingly
      tester = tester && ((game_check_edge(g, i, j, 0) != 1) &&
                          (game_check_edge(g, i, j, 3) != 1));
      if (tester == false) {
        return false;
      }
    }
  }

  return tester;
}

static void find_all_solutions(uint pos, uint len, cgame currrent_game,
                               uint *count, bool *breakdown,
                               cgame *game_won_state) {
  // game_print(currrent_game);

  if (breakdown != NULL &&
      *breakdown) // ugly fucking "if", i want to kill myself
    return;
  if (pos == len) {
    if (game_is_well_paired2(currrent_game) && game_is_connected(currrent_game)) {
      if (breakdown != NULL) // wtf
        *breakdown = true;
      if (game_won_state != NULL) // can be removed
        *game_won_state = game_copy(currrent_game);
      (*count)++;
    }
    return;
  }
  shape cur_shape = currrent_game->shapes[pos];
  uint i = pos / currrent_game->nb_cols;
  uint j = pos % currrent_game->nb_cols; // possible optimization by passing i
                                         // and j as arguments but maybe not
  switch (cur_shape) {
  case EMPTY:
    // !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! For Empty, check back
    find_all_solutions(pos + 1, len, currrent_game, count, breakdown,
                       game_won_state);
    return;
  case CROSS:
    // For CROSS, we can execute just with one direction, cuz rest will be
    // similar
    for (direction d = NORTH; d <= NORTH; d++) {
      currrent_game->orientations[pos] = d;

      if (is_valid_orientation(currrent_game, i, j)) {
        find_all_solutions(pos + 1, len, currrent_game, count, breakdown,
                           game_won_state);
      }
    }
    return;
  case SEGMENT:
    // For SEGMENT, we can execute just 2 directions
    currrent_game->orientations[pos] = NORTH;
    if (is_valid_orientation(currrent_game, i, j)) {
      find_all_solutions(pos + 1, len, currrent_game, count, breakdown,
                         game_won_state);
    }
    currrent_game->orientations[pos] = WEST;
    if (is_valid_orientation(currrent_game, i, j)) {
      find_all_solutions(pos + 1, len, currrent_game, count, breakdown,
                         game_won_state);
    }
    return;
  default:
    for (int d = 0; d < 4; d++) {
      currrent_game->orientations[pos] = d;
      if (is_valid_orientation(currrent_game, i, j)) {
        find_all_solutions(pos + 1, len, currrent_game, count, breakdown,
                           game_won_state);
      }
    }
    return;
  }
}

bool game_solve(game g) {
  if (!g)
    return false;
  uint count = 0;
  bool breakdown = false;
  cgame game_won_state = NULL;
  game tmp = game_copy(g);
  find_all_solutions(0, g->nb_rows * g->nb_cols, tmp, &count, &breakdown,
                     &game_won_state);
  if (breakdown) {
    for (uint i = 0; i < g->nb_rows; i++) {
      for (uint j = 0; j < g->nb_cols; j++) {
        direction d = game_get_piece_orientation(game_won_state, i, j);
        game_set_piece_orientation(g, i, j, d);
      }
    }
  }
  game_delete(tmp);
  return breakdown;
}

uint game_nb_solutions(cgame g) {
  if (!g)
    return -1;
  uint count = 0;
  game tmp = game_copy(g);
  find_all_solutions(0, g->nb_rows * g->nb_cols, tmp, &count, NULL, NULL);
  game_delete(tmp);
  return count;
}

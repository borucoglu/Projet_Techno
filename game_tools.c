#include "game.h"
#include "queue.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "history.h"
#include <stdbool.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <assert.h>

static shape identify_shape_from_char(char theShape){
	switch (theShape)
	{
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

static direction identify_direction_from_char(char theOrientation){
	switch (theOrientation)
	{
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

game game_load(char* filename){

	FILE *flux = fopen(filename, "r");
	int nb_rows;
	int nb_cols;
	int wrapping;
	fscanf(flux, "%d %d %d", &nb_rows, &nb_cols, &wrapping);

	fgetc(flux); // pour se debarasser de retour a la ligne

	shape shapes[nb_rows * nb_rows];
	direction orientations[nb_rows * nb_cols];

	for (int i = 0; i < nb_rows; i++){
		for (int j = 0; j < nb_cols; j++){
			shapes[i * nb_cols + j] = identify_shape_from_char(fgetc(flux));
			orientations[i * nb_cols + j] = identify_direction_from_char(fgetc(flux));
			fgetc(flux); // pour se debarasser de retour a la ligne ou d'espaces
		}
		fgetc(flux);
	}

	fclose(flux);
	return game_new_ext(nb_rows, nb_cols, shapes, orientations, wrapping);
}

static char identify_shape_from_game(shape theShape){
	switch (theShape)
	{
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

static char identify_direction_from_game(direction theOrientation){
	switch (theOrientation)
	{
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

void game_save(cgame g, char* filename){
	FILE *flux = fopen(filename, "w");
	int nb_rows = g->nb_rows;
	int nb_cols = g->nb_cols;
	int wrapping = g->wrapping;

	char theShape;
	char theOrientation;

	fprintf(flux, "%d %d %d\n", nb_rows, nb_cols, wrapping);
	for (int i = 0; i < nb_rows; i++){
		for (int j = 0; j < nb_cols; j++){
			theShape = identify_shape_from_game(game_get_piece_shape(g, i, j));
			theOrientation = identify_direction_from_game(game_get_piece_orientation(g, i, j));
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
static bool _decode_shape(uint code, shape *s, direction *o)
{
  assert(code >= 0 && code < 16);
  assert(s);
  assert(o);
  for (int i = 0; i < NB_SHAPES; i++)
    for (int j = 0; j < NB_DIRS; j++)
      if (code == _code[i][j])
      {
        *s = i;
        *o = j;
        return true;
      }
  return false;
}

/* ************************************************************************** */

/** add an half-edge in the direction d */
static void _add_half_edge(game g, uint i, uint j, direction d)
{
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
static bool _add_edge(game g, uint i, uint j, direction d)
{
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

typedef struct{
	uint i;
	uint j;
} position;

static position *create_position(uint i, uint j){
	position *p = malloc(sizeof(position));
	p->i = i;
	p->j = j;
	return p;
}

static void delete_position(position *p){
	free(p);
}

static void add_to_queue(queue *q, uint i, uint j){
	position *p = create_position(i, j);
	if (rand()%2==0){
		queue_push_head(q, p);
	} else {
		queue_push_tail(q, p);
	}
}

static position *pop_from_queue(queue *q){
	position *p;
	if (rand()%2==0){
		p = queue_pop_tail(q);
	} else {
		p = queue_pop_head(q);
	}
	return p;
}

static void _game_get_random_case(uint nb_rows, uint nb_cols, uint *i, uint *j, uint *d){
	*i = rand() % nb_rows;
    *j = rand() % nb_cols;
    *d = rand() % NB_DIRS;
}

static void _game_init_base(game g, uint i, uint j, direction d, queue *q){
	game_set_piece_shape(g, i, j, ENDPOINT);
	game_set_piece_orientation(g, i, j, d);
	
	uint i_next, j_next;
	if(game_get_ajacent_square(g, i, j, d, &i_next, &j_next)){
		add_to_queue(q, i, j);

		_add_edge(g, i, j, d);
	}
	
}

static bool _game_is_complete(uint index, uint nb_rows, uint nb_cols, uint nb_empty){
	return index >= nb_rows * nb_cols - nb_empty;
}

static bool _game_has_empty_adjacent(game g, uint i, uint j, uint *direction_empty){
	uint i_next, j_next;
	for (uint d = 0; d < NB_DIRS; d++){
		if (game_get_ajacent_square(g, i, j, d, &i_next, &j_next)){
			if (game_get_piece_shape(g, i_next, j_next) == EMPTY){
				*direction_empty = d;
				return true;
			}
		}
	}
	return false;
}

/* ************************************************************************** */

game game_random(uint nb_rows, uint nb_cols, bool wrapping, uint nb_empty, uint nb_extra){
	game game_random = game_new_empty_ext(nb_rows, nb_cols, wrapping);
	queue *q = queue_new();
	// Initial case
	uint i, j, d;
	_game_get_random_case(nb_rows, nb_cols, &i, &j, &d);
	add_to_queue(q, i, j);
	_game_init_base(game_random, i, j, d, q);
	uint index = 0;
	while (!_game_is_complete(index, nb_rows, nb_cols, nb_empty)){
		position *last = pop_from_queue(q);
		uint candidate_i = last->i, candidate_j = last->j, candidate_d;
		delete_position(last);
		if (_game_has_empty_adjacent(game_random, candidate_i, candidate_j, &candidate_d)){
			game_get_ajacent_square(game_random, candidate_i, candidate_j, candidate_d, &candidate_i, &candidate_j);
			add_to_queue(q, candidate_i, candidate_j);
			_add_edge(game_random, candidate_i, candidate_j, candidate_d);
		}
		index++;
	}
	queue_free(q);
	return game_random;
}
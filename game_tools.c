#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "history.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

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

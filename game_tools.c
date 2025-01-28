#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "history.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static shape identify_shape(char theShape){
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

static direction identify_orientation(char theOrientation){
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
		printf("warning: invalid orientation\n");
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

	char c;
	int index = 0;
	while (c != EOF && index < nb_rows*nb_cols){
		shapes[index] = identify_shape(fgetc(flux));
		orientations[index] = identify_orientation(fgetc(flux));
		fgetc(flux); // pour se debarasser de retour a la ligne ou d'espaces
		index++;
	}

	return game_new_ext(nb_rows, nb_cols, shapes, orientations, wrapping);
}

void game_save(cgame g, char* filename){
	return;
}

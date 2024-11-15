#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "game_aux.h"
#include "game_struct.h"

void game_print(cgame g) { 
  
  char shapes[] = "    ^>v<|-|-└┌┐┘┴├┬┤";
  for (int i = 0; i < DEFAULT_SIZE; i++){
    for (int j = 0; j < DEFAULT_SIZE; j++){
      shape one = game_get_piece_shape(g, i, j);
      direction two = game_get_piece_orientation(g, i, j);
      printf("%c ", shapes[one*NB_SHAPES+two-1]);
    }
    printf("\n");
  }
  return;
}

game game_default(void) {
  shape expected_shapes[DEFAULT_SIZE * DEFAULT_SIZE] = {
      CORNER,  ENDPOINT, ENDPOINT, CORNER,   ENDPOINT, 
      TEE,     TEE,      TEE,      TEE,      TEE,      
      ENDPOINT,ENDPOINT, TEE,      ENDPOINT, SEGMENT, 
      ENDPOINT, TEE,     TEE,      CORNER,   SEGMENT, 
      ENDPOINT, TEE,     ENDPOINT, ENDPOINT, ENDPOINT};

  direction expected_directions[DEFAULT_SIZE * DEFAULT_SIZE] = {
      WEST,  NORTH, WEST,  NORTH, SOUTH, 
      SOUTH, WEST,  NORTH, EAST, EAST, 
      EAST,  NORTH, WEST,  WEST, EAST,  
      SOUTH, SOUTH, NORTH, WEST, NORTH, 
      EAST,  WEST,  SOUTH, EAST, SOUTH};
  
  return game_new(expected_shapes, expected_directions);
}

game game_default_solution(void) { 
  shape s[DEFAULT_SIZE*DEFAULT_SIZE] = {
      CORNER,  ENDPOINT, ENDPOINT, CORNER,   ENDPOINT, 
      TEE,     TEE,      TEE,      TEE,      TEE,      
      ENDPOINT,ENDPOINT, TEE,      ENDPOINT, SEGMENT, 
      ENDPOINT, TEE,     TEE,      CORNER,   SEGMENT, 
      ENDPOINT, TEE,     ENDPOINT, ENDPOINT, ENDPOINT};
  direction o[DEFAULT_SIZE*DEFAULT_SIZE] = {
      EAST, WEST, EAST, SOUTH, SOUTH,
      EAST, SOUTH, SOUTH, NORTH, WEST,
      NORTH, NORTH, EAST, WEST, NORTH,
      EAST, SOUTH, NORTH, SOUTH, NORTH,
      EAST, NORTH, WEST, NORTH, NORTH
  };
  
  
  return game_new(s,o); 
};

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d, uint *pi_next, uint *pj_next) {
  switch (d)
  {
  case NORTH:
    if (i == 0){
      return false;
    }
    *pi_next = i-1;
    *pj_next = j;
    break;
  case SOUTH:
    if (i == DEFAULT_SIZE-1){
      return false;
    }
    *pi_next = i+1;
    *pj_next = j;
    break;
  case WEST:
    if (j == 0){
      return false;
    }
    *pi_next = i;
    *pj_next = j-1;
    break;
  case EAST:
    if (j == DEFAULT_SIZE-1){
      return false;
    }
    *pi_next = i;
    *pj_next = j+1;
    break;
  default:
    break;
  }
  if (*pi_next < 0 || *pi_next > DEFAULT_SIZE || *pj_next < 0 || *pj_next > DEFAULT_SIZE){
      fprintf(stderr,"Square is outside the grid");
      return false;
  }
  return true;
};

bool game_has_half_edge(cgame g, uint i, uint j, direction d) { return true; }

edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
  return NOEDGE;
};

bool game_is_well_paired(cgame g) {
  bool tester = true;
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      tester = tester && ((game_check_edge(g, i, j, 0) != 1) &&
                (game_check_edge(g, i, j, 1) != 1) &&
                (game_check_edge(g, i, j, 2) != 1) &&
                (game_check_edge(g, i, j, 3) != 1));
    }
  }
  
  return tester; } //#41

bool game_is_connected(cgame g) { return true; }
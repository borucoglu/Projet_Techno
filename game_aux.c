#include "game_aux.h"

#include <stdbool.h>
#include <stdlib.h>

#include "game_struct.h"

void game_print(cgame g) { return; };

game game_default(void) { return NULL; };

game game_default_solution(void) { return NULL; };

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d,
                             uint *pi_next, uint *pj_next) {
  return true;
};

bool game_has_half_edge(cgame g, uint i, uint j, direction d) { return true; }

edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
  return NOEDGE;
};

bool game_is_well_paired(cgame g) { return true; }

bool game_is_connected(cgame g) { return true; }
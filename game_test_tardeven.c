#include <stdbool.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
//--------------------------------------------------------------------------------------
int test_dummy(void) { return EXIT_SUCCESS; }
//---------------------------------------------------------------------------------------

bool test_game_copy(void) {
  game initial_game = game_default();
  game copied_game = game_copy(initial_game);

  bool same_piece = true;
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(initial_game, i, j) !=
              game_get_piece_shape(copied_game, i, j) ||
          game_get_piece_orientation(initial_game, i, j) !=
              game_get_piece_orientation(copied_game, i, j)) {
        same_piece = false;
      }
    }
  }
  game_delete(initial_game);
  game_delete(copied_game);

  return same_piece;
}
//---------------------------------------------------------------------------------------------

bool test_game_set_piece_orientation(void) {
  game g = game_new_empty();
  direction d[] = {NORTH, SOUTH, EAST, WEST};
  for (int i = 0; i < 4; i++) {
    game_set_piece_orientation(g, 0, 0, d[i]);

    if (game_get_piece_orientation(g, 0, 0) != d[i]) {
      game_delete(g);
      return false;
    }
  }
  game_delete(g);
  return true;
}

bool test_game_get_piece_orientation(void) {
  game g = game_new_empty();
  direction d[] = {NORTH, SOUTH, EAST, WEST};
  for (int i = 0; i < 4; i++) {
    game_set_piece_orientation(g, 0, 0, d[i]);

    if (game_get_piece_orientation(g, 0, 0) != d[i]) {
      game_delete(g);
      return false;
    }
  }
  game_delete(g);
  return true;
}
//-------------------------------------------------------------------------------------------------------

bool test_game_reset_orientation(void) {
  game g = game_default();
  game_set_piece_orientation(g, 0, 0, WEST);
  game_set_piece_orientation(g, 0, 1, SOUTH);
  game_set_piece_orientation(g, 1, 1, EAST);
  game_set_piece_orientation(g, 1, 2, NORTH);
  game_reset_orientation(g);

  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_orientation(g, i, j) != NORTH) {
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);
  return true;
}
//-------------------------------------------------------------------------------------------------------------

bool test_game_default(void) {
  game g = game_default();

  if (g == NULL) {
    game_delete(g);
    return false;
  }

  shape expected_shapes[5][5] = {{CORNER, ENDPOINT, ENDPOINT, CORNER, ENDPOINT},
                                 {TEE, TEE, TEE, TEE, TEE},
                                 {ENDPOINT, ENDPOINT, TEE, ENDPOINT, SEGMENT},
                                 {ENDPOINT, TEE, TEE, CORNER, SEGMENT},
                                 {ENDPOINT, TEE, ENDPOINT, ENDPOINT, ENDPOINT}};

  direction expected_directions[5][5] = {{WEST, NORTH, WEST, NORTH, SOUTH},
                                         {SOUTH, WEST, NORTH, EAST, EAST},
                                         {EAST, NORTH, WEST, WEST, EAST},
                                         {SOUTH, SOUTH, NORTH, WEST, NORTH},
                                         {EAST, WEST, SOUTH, EAST, SOUTH}};

  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g, i, j) != expected_shapes[i][j] ||
          game_get_piece_orientation(g, i, j) != expected_directions[i][j]) {
        game_delete(g);
        return false;
      }
    }
  }

  game_delete(g);
  return true;
}
//---------------------------------------------------------------------------------------------------------

bool test_game_has_half_edge(void) {
  game g = game_default();
  /* test segment*/
  game_set_piece_shape(g, 2, 2, SEGMENT);

  game_set_piece_orientation(g, 2, 2, SOUTH);
  if (game_has_half_edge(g, 2, 2, SOUTH) != true ||
      game_has_half_edge(g, 2, 2, NORTH) != true ||
      game_has_half_edge(g, 2, 2, WEST) != false ||
      game_has_half_edge(g, 2, 2, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, NORTH);
  if (game_has_half_edge(g, 2, 2, SOUTH) != true ||
      game_has_half_edge(g, 2, 2, NORTH) != true ||
      game_has_half_edge(g, 2, 2, WEST) != false ||
      game_has_half_edge(g, 2, 2, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, WEST);
  if (game_has_half_edge(g, 2, 2, SOUTH) != false ||
      game_has_half_edge(g, 2, 2, NORTH) != false ||
      game_has_half_edge(g, 2, 2, WEST) != true ||
      game_has_half_edge(g, 2, 2, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, EAST);
  if (game_has_half_edge(g, 2, 2, SOUTH) != false ||
      game_has_half_edge(g, 2, 2, NORTH) != false ||
      game_has_half_edge(g, 2, 2, WEST) != true ||
      game_has_half_edge(g, 2, 2, EAST) != true) {
    return false;
  }
  /* fin segment*/

  /*test corner*/
  game_set_piece_shape(g, 2, 2, CORNER);

  game_set_piece_orientation(g, 2, 2, EAST);
  if (game_has_half_edge(g, 2, 2, SOUTH) != true ||
      game_has_half_edge(g, 2, 2, NORTH) != false ||
      game_has_half_edge(g, 2, 2, WEST) != false ||
      game_has_half_edge(g, 2, 2, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, SOUTH);
  if (game_has_half_edge(g, 2, 2, SOUTH) != true ||
      game_has_half_edge(g, 2, 2, NORTH) != false ||
      game_has_half_edge(g, 2, 2, WEST) != true ||
      game_has_half_edge(g, 2, 2, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, WEST);
  if (game_has_half_edge(g, 2, 2, SOUTH) != false ||
      game_has_half_edge(g, 2, 2, NORTH) != true ||
      game_has_half_edge(g, 2, 2, WEST) != true ||
      game_has_half_edge(g, 2, 2, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, NORTH);
  if (game_has_half_edge(g, 2, 2, SOUTH) != false ||
      game_has_half_edge(g, 2, 2, NORTH) != true ||
      game_has_half_edge(g, 2, 2, WEST) != false ||
      game_has_half_edge(g, 2, 2, EAST) != true) {
    return false;
  }
  /*fin corner*/

  /*debut endpoint*/
  game_set_piece_shape(g, 2, 2, ENDPOINT);

  game_set_piece_orientation(g, 2, 2, NORTH);
  if (game_has_half_edge(g, 2, 2, SOUTH) != false ||
      game_has_half_edge(g, 2, 2, NORTH) != true ||
      game_has_half_edge(g, 2, 2, WEST) != false ||
      game_has_half_edge(g, 2, 2, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, SOUTH);
  if (game_has_half_edge(g, 2, 2, SOUTH) != true ||
      game_has_half_edge(g, 2, 2, NORTH) != false ||
      game_has_half_edge(g, 2, 2, WEST) != false ||
      game_has_half_edge(g, 2, 2, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, EAST);
  if (game_has_half_edge(g, 2, 2, SOUTH) != false ||
      game_has_half_edge(g, 2, 2, NORTH) != false ||
      game_has_half_edge(g, 2, 2, WEST) != false ||
      game_has_half_edge(g, 2, 2, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, WEST);
  if (game_has_half_edge(g, 2, 2, SOUTH) != false ||
      game_has_half_edge(g, 2, 2, NORTH) != false ||
      game_has_half_edge(g, 2, 2, WEST) != true ||
      game_has_half_edge(g, 2, 2, EAST) != false) {
    return false;
  }
  /*fin endpoint*/

  /*debut tee*/
  game_set_piece_shape(g, 2, 2, TEE);

  game_set_piece_orientation(g, 2, 2, NORTH);
  if (game_has_half_edge(g, 2, 2, SOUTH) != false ||
      game_has_half_edge(g, 2, 2, NORTH) != true ||
      game_has_half_edge(g, 2, 2, WEST) != true ||
      game_has_half_edge(g, 2, 2, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, SOUTH);
  if (game_has_half_edge(g, 2, 2, SOUTH) != true ||
      game_has_half_edge(g, 2, 2, NORTH) != false ||
      game_has_half_edge(g, 2, 2, WEST) != true ||
      game_has_half_edge(g, 2, 2, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, EAST);
  if (game_has_half_edge(g, 2, 2, SOUTH) != true ||
      game_has_half_edge(g, 2, 2, NORTH) != true ||
      game_has_half_edge(g, 2, 2, WEST) != false ||
      game_has_half_edge(g, 2, 2, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, WEST);
  if (game_has_half_edge(g, 2, 2, SOUTH) != true ||
      game_has_half_edge(g, 2, 2, NORTH) != true ||
      game_has_half_edge(g, 2, 2, WEST) != true ||
      game_has_half_edge(g, 2, 2, EAST) != false) {
    return false;
  }
  /*fin tee*/

  /*debut empty*/
  game_set_piece_shape(g, 2, 2, EMPTY);

  game_set_piece_orientation(g, 2, 2, NORTH);
  if (game_has_half_edge(g, 2, 2, SOUTH) != false ||
      game_has_half_edge(g, 2, 2, NORTH) != false ||
      game_has_half_edge(g, 2, 2, WEST) != false ||
      game_has_half_edge(g, 2, 2, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, SOUTH);
  if (game_has_half_edge(g, 2, 2, SOUTH) != false ||
      game_has_half_edge(g, 2, 2, NORTH) != false ||
      game_has_half_edge(g, 2, 2, WEST) != false ||
      game_has_half_edge(g, 2, 2, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, EAST);
  if (game_has_half_edge(g, 2, 2, SOUTH) != false ||
      game_has_half_edge(g, 2, 2, NORTH) != false ||
      game_has_half_edge(g, 2, 2, WEST) != false ||
      game_has_half_edge(g, 2, 2, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, WEST);
  if (game_has_half_edge(g, 2, 2, SOUTH) != false ||
      game_has_half_edge(g, 2, 2, NORTH) != false ||
      game_has_half_edge(g, 2, 2, WEST) != false ||
      game_has_half_edge(g, 2, 2, EAST) != false) {
    return false;
  }
  /*fin empty*/
  /*debut cross*/
  game_set_piece_shape(g, 2, 2, CROSS);

  game_set_piece_orientation(g, 2, 2, NORTH);
  if (game_has_half_edge(g, 2, 2, SOUTH) != true ||
      game_has_half_edge(g, 2, 2, NORTH) != true ||
      game_has_half_edge(g, 2, 2, WEST) != true ||
      game_has_half_edge(g, 2, 2, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, SOUTH);
  if (game_has_half_edge(g, 2, 2, SOUTH) != true ||
      game_has_half_edge(g, 2, 2, NORTH) != true ||
      game_has_half_edge(g, 2, 2, WEST) != true ||
      game_has_half_edge(g, 2, 2, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, EAST);
  if (game_has_half_edge(g, 2, 2, SOUTH) != true ||
      game_has_half_edge(g, 2, 2, NORTH) != true ||
      game_has_half_edge(g, 2, 2, WEST) != true ||
      game_has_half_edge(g, 2, 2, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 2, 2, WEST);
  if (game_has_half_edge(g, 2, 2, SOUTH) != true ||
      game_has_half_edge(g, 2, 2, NORTH) != true ||
      game_has_half_edge(g, 2, 2, WEST) != true ||
      game_has_half_edge(g, 2, 2, EAST) != true) {
    return false;
  }
  game_delete(g);
  return true;
}

bool test_game_has_half_edge_Sborder(void) {
  game g = game_default();
  //---------- ligne en haut --------------------
  game_set_piece_shape(g, 0, 0, SEGMENT);
  game_set_piece_orientation(g, 0, 0, NORTH);
  if (game_has_half_edge(g, 0, 0, NORTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 0, 0, SOUTH);
  if (game_has_half_edge(g, 0, 0, NORTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 0, 0, EAST);
  if (game_has_half_edge(g, 0, 0, NORTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 0, 0, WEST);
  if (game_has_half_edge(g, 0, 0, NORTH) != false) {
    return false;
  }
  //---------------------------------------------------
  //---------------- ligne gauche----------------------
  game_set_piece_shape(g, 3, 0, SEGMENT);
  game_set_piece_orientation(g, 3, 0, NORTH);
  if (game_has_half_edge(g, 3, 0, WEST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 3, 0, SOUTH);
  if (game_has_half_edge(g, 3, 0, WEST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 3, 0, EAST);
  if (game_has_half_edge(g, 3, 0, WEST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 3, 0, WEST);
  if (game_has_half_edge(g, 3, 0, WEST) != true) {
    return false;
  }
  //---------------------------------------------------
  //--------------- ligne bas -------------------------
  game_set_piece_shape(g, 4, 4, SEGMENT);
  game_set_piece_orientation(g, 4, 4, NORTH);
  if (game_has_half_edge(g, 4, 4, SOUTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 4, 4, SOUTH);
  if (game_has_half_edge(g, 4, 4, SOUTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 4, 4, EAST);
  if (game_has_half_edge(g, 4, 4, SOUTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 4, 4, WEST);
  if (game_has_half_edge(g, 4, 4, SOUTH) != false) {
    return false;
  }
  //----------------------------------------------------
  //---------------- ligne droite ----------------------
  game_set_piece_shape(g, 2, 4, SEGMENT);
  game_set_piece_orientation(g, 2, 4, NORTH);
  if (game_has_half_edge(g, 2, 4, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 4, SOUTH);
  if (game_has_half_edge(g, 2, 4, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 4, EAST);
  if (game_has_half_edge(g, 2, 4, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 2, 4, WEST);
  if (game_has_half_edge(g, 2, 4, EAST) != true) {
    return false;
  }
  //-------------------------------------------------
  game_delete(g);
  return true;
}

bool test_game_has_half_edge_Cborder(void) {
  game g = game_default();
  //---------- ligne en haut --------------------
  game_set_piece_shape(g, 0, 1, CORNER);
  game_set_piece_orientation(g, 0, 1, NORTH);
  if (game_has_half_edge(g, 0, 1, NORTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 0, 1, SOUTH);
  if (game_has_half_edge(g, 0, 1, NORTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 0, 1, EAST);
  if (game_has_half_edge(g, 0, 1, NORTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 0, 1, WEST);
  if (game_has_half_edge(g, 0, 1, NORTH) != true) {
    return false;
  }
  //---------------------------------------------------
  //---------------- ligne gauche----------------------
  game_set_piece_shape(g, 1, 0, CORNER);
  game_set_piece_orientation(g, 1, 0, NORTH);
  if (game_has_half_edge(g, 1, 0, WEST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 1, 0, SOUTH);
  if (game_has_half_edge(g, 1, 0, WEST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 1, 0, EAST);
  if (game_has_half_edge(g, 1, 0, WEST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 1, 0, WEST);
  if (game_has_half_edge(g, 1, 0, WEST) != true) {
    return false;
  }
  //---------------------------------------------------
  //--------------- ligne bas -------------------------
  game_set_piece_shape(g, 4, 0, CORNER);
  game_set_piece_orientation(g, 4, 0, NORTH);
  if (game_has_half_edge(g, 4, 0, SOUTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 4, 0, SOUTH);
  if (game_has_half_edge(g, 4, 0, SOUTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 4, 0, EAST);
  if (game_has_half_edge(g, 4, 0, SOUTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 4, 0, WEST);
  if (game_has_half_edge(g, 4, 0, SOUTH) != false) {
    return false;
  }
  //----------------------------------------------------
  //---------------- ligne droite ----------------------
  game_set_piece_shape(g, 1, 4, CORNER);
  game_set_piece_orientation(g, 1, 4, NORTH);
  if (game_has_half_edge(g, 1, 4, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 1, 4, SOUTH);
  if (game_has_half_edge(g, 1, 4, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 1, 4, EAST);
  if (game_has_half_edge(g, 1, 4, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 1, 4, WEST);
  if (game_has_half_edge(g, 1, 4, EAST) != false) {
    return false;
  }
  //-------------------------------------------------
  game_delete(g);
  return true;
}

bool test_game_has_half_edge_Eborder(void) {
  game g = game_default();
  //---------- ligne en haut --------------------
  game_set_piece_shape(g, 0, 2, ENDPOINT);
  game_set_piece_orientation(g, 0, 2, NORTH);
  if (game_has_half_edge(g, 0, 2, NORTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 0, 2, SOUTH);
  if (game_has_half_edge(g, 0, 2, NORTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 0, 2, EAST);
  if (game_has_half_edge(g, 0, 2, NORTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 0, 2, WEST);
  if (game_has_half_edge(g, 0, 2, NORTH) != false) {
    return false;
  }
  //---------------------------------------------------
  //---------------- ligne gauche----------------------
  game_set_piece_shape(g, 2, 0, ENDPOINT);
  game_set_piece_orientation(g, 2, 0, NORTH);
  if (game_has_half_edge(g, 2, 0, WEST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 0, SOUTH);
  if (game_has_half_edge(g, 2, 0, WEST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 0, EAST);
  if (game_has_half_edge(g, 2, 0, WEST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 0, WEST);
  if (game_has_half_edge(g, 2, 0, WEST) != true) {
    return false;
  }
  //---------------------------------------------------
  //--------------- ligne bas -------------------------
  game_set_piece_shape(g, 4, 1, ENDPOINT);
  game_set_piece_orientation(g, 4, 1, NORTH);
  if (game_has_half_edge(g, 4, 1, SOUTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 4, 1, SOUTH);
  if (game_has_half_edge(g, 4, 1, SOUTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 4, 1, EAST);
  if (game_has_half_edge(g, 4, 1, SOUTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 4, 1, WEST);
  if (game_has_half_edge(g, 4, 1, SOUTH) != false) {
    return false;
  }
  //----------------------------------------------------
  //---------------- ligne droite ----------------------
  game_set_piece_shape(g, 2, 4, ENDPOINT);
  game_set_piece_orientation(g, 2, 4, NORTH);
  if (game_has_half_edge(g, 2, 4, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 4, SOUTH);
  if (game_has_half_edge(g, 2, 4, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 2, 4, EAST);
  if (game_has_half_edge(g, 2, 4, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 2, 4, WEST);
  if (game_has_half_edge(g, 2, 4, EAST) != false) {
    return false;
  }
  //-------------------------------------------------
  game_delete(g);
  return true;
}

bool test_game_has_half_edge_Tborder(void) {
  game g = game_default();
  //---------- ligne en haut --------------------
  game_set_piece_shape(g, 0, 3, TEE);
  game_set_piece_orientation(g, 0, 3, NORTH);
  if (game_has_half_edge(g, 0, 3, NORTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 0, 3, SOUTH);
  if (game_has_half_edge(g, 0, 3, NORTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 0, 3, EAST);
  if (game_has_half_edge(g, 0, 3, NORTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 0, 3, WEST);
  if (game_has_half_edge(g, 0, 3, NORTH) != true) {
    return false;
  }
  //---------------------------------------------------
  //---------------- ligne gauche----------------------
  game_set_piece_shape(g, 3, 0, TEE);
  game_set_piece_orientation(g, 3, 0, NORTH);
  if (game_has_half_edge(g, 3, 0, WEST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 3, 0, SOUTH);
  if (game_has_half_edge(g, 3, 0, WEST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 3, 0, EAST);
  if (game_has_half_edge(g, 3, 0, WEST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 3, 0, WEST);
  if (game_has_half_edge(g, 3, 0, WEST) != true) {
    return false;
  }
  //---------------------------------------------------
  //--------------- ligne bas -------------------------
  game_set_piece_shape(g, 4, 2, TEE);
  game_set_piece_orientation(g, 4, 2, NORTH);
  if (game_has_half_edge(g, 4, 2, SOUTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 4, 2, SOUTH);
  if (game_has_half_edge(g, 4, 2, SOUTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 4, 2, EAST);
  if (game_has_half_edge(g, 4, 2, SOUTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 4, 2, WEST);
  if (game_has_half_edge(g, 4, 2, SOUTH) != true) {
    return false;
  }
  //----------------------------------------------------
  //---------------- ligne droite ----------------------
  game_set_piece_shape(g, 3, 4, TEE);
  game_set_piece_orientation(g, 3, 4, NORTH);
  if (game_has_half_edge(g, 3, 4, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 3, 4, SOUTH);
  if (game_has_half_edge(g, 3, 4, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 3, 4, EAST);
  if (game_has_half_edge(g, 3, 4, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 3, 4, WEST);
  if (game_has_half_edge(g, 3, 4, EAST) != false) {
    return false;
  }
  //-------------------------------------------------
  game_delete(g);
  return true;
}

bool test_game_has_half_edge_EMborder(void) {
  game g = game_default();
  //---------- ligne en haut --------------------
  game_set_piece_shape(g, 0, 4, EMPTY);
  game_set_piece_orientation(g, 0, 4, NORTH);
  if (game_has_half_edge(g, 0, 4, NORTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 0, 4, SOUTH);
  if (game_has_half_edge(g, 0, 4, NORTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 0, 4, EAST);
  if (game_has_half_edge(g, 0, 4, NORTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 0, 4, WEST);
  if (game_has_half_edge(g, 0, 4, NORTH) != false) {
    return false;
  }
  //---------------------------------------------------
  //---------------- ligne gauche----------------------
  game_set_piece_shape(g, 0, 0, EMPTY);
  game_set_piece_orientation(g, 0, 0, NORTH);
  if (game_has_half_edge(g, 0, 0, WEST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 0, 0, SOUTH);
  if (game_has_half_edge(g, 0, 0, WEST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 0, 0, EAST);
  if (game_has_half_edge(g, 0, 0, WEST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 0, 0, WEST);
  if (game_has_half_edge(g, 0, 0, WEST) != false) {
    return false;
  }
  //---------------------------------------------------
  //--------------- ligne bas -------------------------
  game_set_piece_shape(g, 4, 3, EMPTY);
  game_set_piece_orientation(g, 4, 3, NORTH);
  if (game_has_half_edge(g, 4, 3, SOUTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 4, 3, SOUTH);
  if (game_has_half_edge(g, 4, 3, SOUTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 4, 3, EAST);
  if (game_has_half_edge(g, 4, 3, SOUTH) != false) {
    return false;
  }
  game_set_piece_orientation(g, 4, 3, WEST);
  if (game_has_half_edge(g, 4, 3, SOUTH) != false) {
    return false;
  }
  //----------------------------------------------------
  //---------------- ligne droite ----------------------
  game_set_piece_shape(g, 0, 4, EMPTY);
  game_set_piece_orientation(g, 0, 4, NORTH);
  if (game_has_half_edge(g, 0, 4, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 0, 4, SOUTH);
  if (game_has_half_edge(g, 0, 4, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 0, 4, EAST);
  if (game_has_half_edge(g, 0, 4, EAST) != false) {
    return false;
  }
  game_set_piece_orientation(g, 0, 4, WEST);
  if (game_has_half_edge(g, 0, 4, EAST) != false) {
    return false;
  }
  //-------------------------------------------------
  game_delete(g);
  return true;
}

bool test_game_has_half_edge_CRborder(void) {
  game g = game_default();
  //---------- ligne en haut --------------------
  game_set_piece_shape(g, 0, 0, CROSS);
  game_set_piece_orientation(g, 0, 0, NORTH);
  if (game_has_half_edge(g, 0, 0, NORTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 0, 0, SOUTH);
  if (game_has_half_edge(g, 0, 0, NORTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 0, 0, EAST);
  if (game_has_half_edge(g, 0, 0, NORTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 0, 0, WEST);
  if (game_has_half_edge(g, 0, 0, NORTH) != true) {
    return false;
  }
  //---------------------------------------------------
  //---------------- ligne gauche----------------------
  game_set_piece_shape(g, 3, 0, CROSS);
  game_set_piece_orientation(g, 3, 0, NORTH);
  if (game_has_half_edge(g, 3, 0, WEST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 3, 0, SOUTH);
  if (game_has_half_edge(g, 3, 0, WEST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 3, 0, EAST);
  if (game_has_half_edge(g, 3, 0, WEST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 3, 0, WEST);
  if (game_has_half_edge(g, 3, 0, WEST) != true) {
    return false;
  }
  //---------------------------------------------------
  //--------------- ligne bas -------------------------
  game_set_piece_shape(g, 4, 4, CROSS);
  game_set_piece_orientation(g, 4, 4, NORTH);
  if (game_has_half_edge(g, 4, 4, SOUTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 4, 4, SOUTH);
  if (game_has_half_edge(g, 4, 4, SOUTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 4, 4, EAST);
  if (game_has_half_edge(g, 4, 4, SOUTH) != true) {
    return false;
  }
  game_set_piece_orientation(g, 4, 4, WEST);
  if (game_has_half_edge(g, 4, 4, SOUTH) != true) {
    return false;
  }
  //----------------------------------------------------
  //---------------- ligne droite ----------------------
  game_set_piece_shape(g, 2, 4, CROSS);
  game_set_piece_orientation(g, 2, 4, NORTH);
  if (game_has_half_edge(g, 2, 4, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 2, 4, SOUTH);
  if (game_has_half_edge(g, 2, 4, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 2, 4, EAST);
  if (game_has_half_edge(g, 2, 4, EAST) != true) {
    return false;
  }
  game_set_piece_orientation(g, 2, 4, WEST);
  if (game_has_half_edge(g, 2, 4, EAST) != true) {
    return false;
  }
  //-------------------------------------------------
  game_delete(g);
  return true;
}

bool test_game_check_edge_south(void) {
  game g = game_default();

  for (shape s1 = EMPTY; s1 < NB_SHAPES; s1++) {
    game_set_piece_shape(g, 2, 2, s1);
    for (shape s2 = EMPTY; s2 < NB_SHAPES; s2++) {
      game_set_piece_shape(g, 3, 2, s2);
      for (direction d1 = NORTH; d1 < NB_DIRS; d1++) {
        game_set_piece_orientation(g, 2, 2, d1);
        for (direction d2 = NORTH; d2 < NB_DIRS; d2++) {
          game_set_piece_orientation(g, 3, 2, d2);
          bool half_edge1 = game_has_half_edge(g, 2, 2, SOUTH);
          bool half_edge2 = game_has_half_edge(g, 3, 2, NORTH);

          edge_status status;
          if (half_edge1 == true && half_edge2 == true) {
            status = MATCH;
          } else if (half_edge1 == true || half_edge2 == true) {
            status = MISMATCH;
          } else if (half_edge1 == false && half_edge2 == false) {
            status = NOEDGE;
          }

          if (game_check_edge(g, 2, 2, SOUTH) != status) {
            return false;
          }
        }
      }
    }
  }
  game_delete(g);
  return true;
}

bool test_game_check_edge_north(void) {
  game g = game_default();

  for (shape s1 = EMPTY; s1 < NB_SHAPES; s1++) {
    game_set_piece_shape(g, 2, 2, s1);
    for (shape s2 = EMPTY; s2 < NB_SHAPES; s2++) {
      game_set_piece_shape(g, 1, 2, s2);
      for (direction d1 = NORTH; d1 < NB_DIRS; d1++) {
        game_set_piece_orientation(g, 2, 2, d1);
        for (direction d2 = NORTH; d2 < NB_DIRS; d2++) {
          game_set_piece_orientation(g, 1, 2, d2);
          bool half_edge1 = game_has_half_edge(g, 2, 2, NORTH);
          bool half_edge2 = game_has_half_edge(g, 1, 2, SOUTH);

          edge_status status;
          if (half_edge1 == true && half_edge2 == true) {
            status = MATCH;
          } else if (half_edge1 == true || half_edge2 == true) {
            status = MISMATCH;
          } else if (half_edge1 == false && half_edge2 == false) {
            status = NOEDGE;
          }

          if (game_check_edge(g, 2, 2, NORTH) != status) {
            return false;
          }
        }
      }
    }
  }
  game_delete(g);
  return true;
}

bool test_game_check_edge_east(void) {
  game g = game_default();

  for (shape s1 = EMPTY; s1 < NB_SHAPES; s1++) {
    game_set_piece_shape(g, 2, 2, s1);
    for (shape s2 = EMPTY; s2 < NB_SHAPES; s2++) {
      game_set_piece_shape(g, 2, 3, s2);
      for (direction d1 = NORTH; d1 < NB_DIRS; d1++) {
        game_set_piece_orientation(g, 2, 2, d1);
        for (direction d2 = NORTH; d2 < NB_DIRS; d2++) {
          game_set_piece_orientation(g, 2, 3, d2);
          bool half_edge1 = game_has_half_edge(g, 2, 2, EAST);
          bool half_edge2 = game_has_half_edge(g, 2, 3, WEST);

          edge_status status;
          if (half_edge1 == true && half_edge2 == true) {
            status = MATCH;
          } else if (half_edge1 == true || half_edge2 == true) {
            status = MISMATCH;
          } else if (half_edge1 == false && half_edge2 == false) {
            status = NOEDGE;
          }

          if (game_check_edge(g, 2, 2, EAST) != status) {
            return false;
          }
        }
      }
    }
  }
  game_delete(g);
  return true;
}

bool test_game_check_edge_west(void) {
  game g = game_default();

  for (shape s1 = EMPTY; s1 < NB_SHAPES; s1++) {
    game_set_piece_shape(g, 2, 2, s1);
    for (shape s2 = EMPTY; s2 < NB_SHAPES; s2++) {
      game_set_piece_shape(g, 2, 1, s2);
      for (direction d1 = NORTH; d1 < NB_DIRS; d1++) {
        game_set_piece_orientation(g, 2, 2, d1);
        for (direction d2 = NORTH; d2 < NB_DIRS; d2++) {
          game_set_piece_orientation(g, 2, 1, d2);
          bool half_edge1 = game_has_half_edge(g, 2, 2, WEST);
          bool half_edge2 = game_has_half_edge(g, 2, 1, EAST);

          edge_status status;
          if (half_edge1 == true && half_edge2 == true) {
            status = MATCH;
          } else if (half_edge1 == true || half_edge2 == true) {
            status = MISMATCH;
          } else if (half_edge1 == false && half_edge2 == false) {
            status = NOEDGE;
          }

          if (game_check_edge(g, 2, 2, WEST) != status) {
            return false;
          }
        }
      }
    }
  }
  game_delete(g);
  return true;
}

bool test_game_check_edge_border(void) {
  game g = game_default();
  //---------- ligne haut-------------------------
  for (int j = 0; j < DEFAULT_SIZE; j++) {
    for (shape s = EMPTY; s < NB_SHAPES; s++) {
      game_set_piece_shape(g, 0, j, s);
      for (direction d = NORTH; d < NB_DIRS; d++) {
        game_set_piece_orientation(g, 0, j, d);
        bool half_edge = game_has_half_edge(g, 0, j, NORTH);
        edge_status status;
        if (half_edge == true) {
          status = MISMATCH;
        } else {
          status = NOEDGE;
        }

        if (game_check_edge(g, 0, j, NORTH) != status) {
          return false;
        }
      }
    }
  }
  //--------------------------------------------------------------------
  //----------------- ligne bas-----------------------------------------
  for (int j = 0; j < DEFAULT_SIZE; j++) {
    for (shape s = EMPTY; s < NB_SHAPES; s++) {
      game_set_piece_shape(g, 4, j, s);
      for (direction d = NORTH; d < NB_DIRS; d++) {
        game_set_piece_orientation(g, 4, j, d);
        bool half_edge = game_has_half_edge(g, 4, j, SOUTH);
        edge_status status;
        if (half_edge == true) {
          status = MISMATCH;
        } else {
          status = NOEDGE;
        }

        if (game_check_edge(g, 4, j, SOUTH) != status) {
          return false;
        }
      }
    }
  }
  //--------------------------------------------------------------------
  //----------------------- ligne gauche--------------------------------
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (shape s = EMPTY; s < NB_SHAPES; s++) {
      game_set_piece_shape(g, i, 0, s);
      for (direction d = NORTH; d < NB_DIRS; d++) {
        game_set_piece_orientation(g, i, 0, d);
        bool half_edge = game_has_half_edge(g, i, 0, WEST);
        edge_status status;
        if (half_edge == true) {
          status = MISMATCH;
        } else {
          status = NOEDGE;
        }

        if (game_check_edge(g, i, 0, WEST) != status) {
          return false;
        }
      }
    }
  }
  //--------------------- ligne droite--------------------------------------
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (shape s = EMPTY; s < NB_SHAPES; s++) {
      game_set_piece_shape(g, i, 4, s);
      for (direction d = NORTH; d < NB_DIRS; d++) {
        game_set_piece_orientation(g, i, 4, d);
        bool half_edge = game_has_half_edge(g, i, 4, EAST);
        edge_status status;
        if (half_edge == true) {
          status = MISMATCH;
        } else {
          status = NOEDGE;
        }

        if (game_check_edge(g, i, 4, EAST) != status) {
          return false;
        }
      }
    }
  }
  //----------------------------------------------------------------------------
  game_delete(g);
  return true;
}

bool test_game_check_edge_wrapping_north(void) {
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
  for (shape s1 = EMPTY; s1 < NB_SHAPES; s1++) {
    game_set_piece_shape(g, 0, 0, s1);
    for (int s2 = EMPTY; s2 < NB_SHAPES; s2++) {
      game_set_piece_shape(g, 2, 0, s2);
      for (direction d1 = NORTH; d1 < NB_DIRS; d1++) {
        game_set_piece_orientation(g, 0, 0, d1);
        for (direction d2 = NORTH; d2 < NB_DIRS; d2++) {
          game_set_piece_orientation(g, 2, 0, d2);
          bool half1 = game_has_half_edge(g, 0, 0, NORTH);
          bool half2 = game_has_half_edge(g, 2, 0, SOUTH);
          edge_status status;
          if (half1 && half2) {
            status = MATCH;
          } else if (half1 || half2) {
            status = MISMATCH;
          } else {
            status = NOEDGE;
          }

          if (game_check_edge(g, 0, 0, NORTH) != status) {
            game_delete(g);
            return false;
          }
        }
      }
    }
  }
  game_delete(g);
  /*-------------------------------------------------------------------------------------------*/
  shape tabs3[15];
  for (int i = 0; i < 15; i++) {
    shape s = rand() % NB_SHAPES;
    tabs3[i] = s;
  }
  direction tabd3[15];
  for (int i = 0; i < 15; i++) {
    direction d = rand() % NB_DIRS;
    tabd3[i] = d;
  }

  game g3 = game_new_ext(5, 3, tabs3, tabd3, true);
  for (shape s1 = EMPTY; s1 < NB_SHAPES; s1++) {
    game_set_piece_shape(g3, 0, 0, s1);
    for (int s2 = EMPTY; s2 < NB_SHAPES; s2++) {
      game_set_piece_shape(g3, 4, 0, s2);
      for (direction d1 = NORTH; d1 < NB_DIRS; d1++) {
        game_set_piece_orientation(g3, 0, 0, d1);
        for (direction d2 = NORTH; d2 < NB_DIRS; d2++) {
          game_set_piece_orientation(g3, 4, 0, d2);
          bool half1 = game_has_half_edge(g3, 0, 0, NORTH);
          bool half2 = game_has_half_edge(g3, 4, 0, SOUTH);
          edge_status status3;
          if (half1 && half2) {
            status3 = MATCH;
          } else if (half1 || half2) {
            status3 = MISMATCH;
          } else {
            status3 = NOEDGE;
          }

          if (game_check_edge(g3, 0, 0, NORTH) != status3) {
            game_delete(g3);
            return false;
          }
        }
      }
    }
  }
  game_delete(g3);
  /*------------------------------------------------------------------------------------------------------------*/
  shape tabs4[25];
  for (int i = 0; i < 25; i++) {
    shape s = rand() % NB_SHAPES;
    tabs4[i] = s;
  }
  direction tabd4[25];
  for (int i = 0; i < 25; i++) {
    direction d = rand() % NB_DIRS;
    tabd4[i] = d;
  }

  game g4 = game_new_ext(5, 5, tabs4, tabd4, true);
  for (shape s1 = EMPTY; s1 < NB_SHAPES; s1++) {
    game_set_piece_shape(g4, 0, 0, s1);
    for (int s2 = EMPTY; s2 < NB_SHAPES; s2++) {
      game_set_piece_shape(g4, 4, 0, s2);
      for (direction d1 = NORTH; d1 < NB_DIRS; d1++) {
        game_set_piece_orientation(g4, 0, 0, d1);
        for (direction d2 = NORTH; d2 < NB_DIRS; d2++) {
          game_set_piece_orientation(g4, 4, 0, d2);
          bool half1 = game_has_half_edge(g4, 0, 0, NORTH);
          bool half2 = game_has_half_edge(g4, 4, 0, SOUTH);
          edge_status status4;
          if (half1 && half2) {
            status4 = MATCH;
          } else if (half1 || half2) {
            status4 = MISMATCH;
          } else {
            status4 = NOEDGE;
          }

          if (game_check_edge(g4, 0, 0, NORTH) != status4) {
            game_delete(g4);
            return false;
          }
        }
      }
    }
  }
  game_delete(g4);
  return true;
}
//-----------------------------
bool test_game_check_edge_wrapping_south(void) {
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
  for (shape s1 = EMPTY; s1 < NB_SHAPES; s1++) {
    game_set_piece_shape(g, 2, 0, s1);
    for (int s2 = EMPTY; s2 < NB_SHAPES; s2++) {
      game_set_piece_shape(g, 0, 0, s2);
      for (direction d1 = NORTH; d1 < NB_DIRS; d1++) {
        game_set_piece_orientation(g, 2, 0, d1);
        for (direction d2 = NORTH; d2 < NB_DIRS; d2++) {
          game_set_piece_orientation(g, 0, 0, d2);
          bool half1 = game_has_half_edge(g, 2, 0, SOUTH);
          bool half2 = game_has_half_edge(g, 0, 0, NORTH);
          edge_status status;
          if (half1 && half2) {
            status = MATCH;
          } else if (half1 || half2) {
            status = MISMATCH;
          } else {
            status = NOEDGE;
          }

          if (game_check_edge(g, 2, 0, SOUTH) != status) {
            game_delete(g);
            return false;
          }
        }
      }
    }
  }
  game_delete(g);
  /*-------------------------------------------------------------------------------------------*/
  shape tabs3[15];
  for (int i = 0; i < 15; i++) {
    shape s = rand() % NB_SHAPES;
    tabs3[i] = s;
  }
  direction tabd3[15];
  for (int i = 0; i < 15; i++) {
    direction d = rand() % NB_DIRS;
    tabd3[i] = d;
  }

  game g3 = game_new_ext(5, 3, tabs3, tabd3, true);
  for (shape s1 = EMPTY; s1 < NB_SHAPES; s1++) {
    game_set_piece_shape(g3, 4, 0, s1);
    for (int s2 = EMPTY; s2 < NB_SHAPES; s2++) {
      game_set_piece_shape(g3, 0, 0, s2);
      for (direction d1 = NORTH; d1 < NB_DIRS; d1++) {
        game_set_piece_orientation(g3, 4, 0, d1);
        for (direction d2 = NORTH; d2 < NB_DIRS; d2++) {
          game_set_piece_orientation(g3, 0, 0, d2);
          bool half1 = game_has_half_edge(g3, 4, 0, SOUTH);
          bool half2 = game_has_half_edge(g3, 0, 0, NORTH);
          edge_status status3;
          if (half1 && half2) {
            status3 = MATCH;
          } else if (half1 || half2) {
            status3 = MISMATCH;
          } else {
            status3 = NOEDGE;
          }

          if (game_check_edge(g3, 4, 0, SOUTH) != status3) {
            game_delete(g3);
            return false;
          }
        }
      }
    }
  }
  game_delete(g3);
  /*------------------------------------------------------------------------------------------------------------*/
  shape tabs4[25];
  for (int i = 0; i < 25; i++) {
    shape s = rand() % NB_SHAPES;
    tabs4[i] = s;
  }
  direction tabd4[25];
  for (int i = 0; i < 25; i++) {
    direction d = rand() % NB_DIRS;
    tabd4[i] = d;
  }

  game g4 = game_new_ext(5, 5, tabs4, tabd4, true);
  for (shape s1 = EMPTY; s1 < NB_SHAPES; s1++) {
    game_set_piece_shape(g4, 4, 0, s1);
    for (int s2 = EMPTY; s2 < NB_SHAPES; s2++) {
      game_set_piece_shape(g4, 0, 0, s2);
      for (direction d1 = NORTH; d1 < NB_DIRS; d1++) {
        game_set_piece_orientation(g4, 4, 0, d1);
        for (direction d2 = NORTH; d2 < NB_DIRS; d2++) {
          game_set_piece_orientation(g4, 0, 0, d2);
          bool half1 = game_has_half_edge(g4, 4, 0, SOUTH);
          bool half2 = game_has_half_edge(g4, 0, 0, NORTH);
          edge_status status4;
          if (half1 && half2) {
            status4 = MATCH;
          } else if (half1 || half2) {
            status4 = MISMATCH;
          } else {
            status4 = NOEDGE;
          }

          if (game_check_edge(g4, 4, 0, SOUTH) != status4) {
            game_delete(g4);
            return false;
          }
        }
      }
    }
  }
  game_delete(g4);
  return true;
}

bool test_won2(void) {
  game g = game_new_empty();
  game_set_piece_shape(g, 0, 0, CORNER);
  game_set_piece_orientation(g, 0, 0, EAST);

  game_set_piece_shape(g, 0, 1, CORNER);
  game_set_piece_orientation(g, 0, 1, SOUTH);

  game_set_piece_shape(g, 1, 0, CORNER);
  game_set_piece_orientation(g, 1, 0, NORTH);

  game_set_piece_shape(g, 1, 1, CORNER);
  game_set_piece_orientation(g, 1, 1, WEST);
  //------------------------------------------------------
  game_set_piece_shape(g, 3, 3, CORNER);
  game_set_piece_orientation(g, 3, 3, EAST);

  game_set_piece_shape(g, 3, 4, CORNER);
  game_set_piece_orientation(g, 3, 4, SOUTH);

  game_set_piece_shape(g, 4, 3, CORNER);
  game_set_piece_orientation(g, 4, 3, NORTH);

  game_set_piece_shape(g, 4, 4, CORNER);
  game_set_piece_orientation(g, 4, 4, WEST);

  if (game_won(g) == true) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

bool test_game_nb_rows(void) {
  game g = game_new_empty_ext(3, 3, false);
  if (game_nb_rows(g) != 3) {
    game_delete(g);
    return false;
  }
  game_delete(g);

  game g1 = game_new_empty_ext(5, 2, true);
  if (game_nb_rows(g1) != 5) {
    game_delete(g1);
    return false;
  }
  game_delete(g1);

  game g2 = game_new_empty_ext(4, 8, false);
  if (game_nb_rows(g2) != 4) {
    game_delete(g2);
    return false;
  }
  game_delete(g2);
  return true;
}

bool test_game_nb_cols(void) {
  game g = game_new_empty_ext(3, 3, false);
  if (game_nb_cols(g) != 3) {
    game_delete(g);
    return false;
  }
  game_delete(g);

  game g1 = game_new_empty_ext(5, 2, true);
  if (game_nb_cols(g1) != 2) {
    game_delete(g1);
    return false;
  }
  game_delete(g1);

  game g2 = game_new_empty_ext(4, 8, false);
  if (game_nb_cols(g2) != 8) {
    game_delete(g2);
    return false;
  }
  game_delete(g2);
  return true;
}

bool test_game_new_empty_ext(void) {
  game g = game_new_empty_ext(5, 5, true);
  if (game_nb_cols(g) != 5 || game_nb_rows(g) != 5 ||
      game_is_wrapping(g) != true) {
    game_delete(g);
    return false;
  }
  shape s;
  direction d;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      s = game_get_piece_shape(g, i, j);
      d = game_get_piece_orientation(g, i, j);
      if (s != EMPTY || d != NORTH) {
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);

  game g1 = game_new_empty_ext(10, 4, false);
  if (game_nb_cols(g1) != 4 || game_nb_rows(g1) != 10 ||
      game_is_wrapping(g1) != false) {
    game_delete(g1);
    return false;
  }
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 4; j++) {
      s = game_get_piece_shape(g1, i, j);
      d = game_get_piece_orientation(g1, i, j);
      if (s != EMPTY || d != NORTH) {
        game_delete(g1);
        return false;
      }
    }
  }
  game_delete(g1);

  game g2 = game_new_empty_ext(4, 9, true);
  if (game_nb_cols(g2) != 9 || game_nb_rows(g2) != 4 ||
      game_is_wrapping(g2) != true) {
    game_delete(g2);
    return false;
  }
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 9; j++) {
      s = game_get_piece_shape(g2, i, j);
      d = game_get_piece_orientation(g2, i, j);
      if (s != EMPTY || d != NORTH) {
        game_delete(g2);
        return false;
      }
    }
  }
  game_delete(g2);
  return true;
}

bool test_game_new_ext_NULL(void) {
  game g = game_new_ext(6, 6, NULL, NULL, false);
  if (game_nb_rows(g) != 6 || game_nb_cols(g) != 6 ||
      game_is_wrapping(g) != false) {
    game_delete(g);
    return false;
  }
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 6; j++) {
      shape s = game_get_piece_shape(g, i, j);
      direction d = game_get_piece_orientation(g, i, j);
      if (s != EMPTY || d != NORTH) {
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);

  game g1 = game_new_ext(4, 8, NULL, NULL, true);
  if (game_nb_rows(g1) != 4 || game_nb_cols(g1) != 8 ||
      game_is_wrapping(g1) != true) {
    game_delete(g1);
    return false;
  }
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 8; j++) {
      shape s = game_get_piece_shape(g1, i, j);
      direction d = game_get_piece_orientation(g1, i, j);
      if (s != EMPTY || d != NORTH) {
        game_delete(g1);
        return false;
      }
    }
  }
  game_delete(g1);

  game g2 = game_new_ext(9, 3, NULL, NULL, false);
  if (game_nb_rows(g2) != 9 || game_nb_cols(g2) != 3 ||
      game_is_wrapping(g2) != false) {
    game_delete(g2);
    return false;
  }
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 3; j++) {
      shape s = game_get_piece_shape(g2, i, j);
      direction d = game_get_piece_orientation(g2, i, j);
      if (s != EMPTY || d != NORTH) {
        game_delete(g2);
        return false;
      }
    }
  }
  game_delete(g2);
  return true;
}

bool test_game_new_ext(void) {
  shape tabs[49];
  for (int i = 0; i < 49; i++) {
    shape s = rand() % NB_SHAPES;
    tabs[i] = s;
  }
  direction tabd[49];
  for (int i = 0; i < 49; i++) {
    direction d = rand() % NB_DIRS;
    tabd[i] = d;
  }

  game g = game_new_ext(7, 7, tabs, tabd, false);
  if (game_nb_cols(g) != 7 || game_nb_rows(g) != 7 ||
      game_is_wrapping(g) != false) {
    game_delete(g);
    return false;
  }
  for (int i = 0; i < 7; i++) {
    for (int j = 0; j < 7; j++) {
      int index = i * 7 + j;
      if (game_get_piece_shape(g, i, j) != tabs[index] ||
          game_get_piece_orientation(g, i, j) != tabd[index]) {
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);
  /*---------------------------------------------------------------------------------*/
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

  game g2 = game_new_ext(3, 8, tabs2, tabd2, true);
  if (game_nb_cols(g2) != 8 || game_nb_rows(g2) != 3 ||
      game_is_wrapping(g2) != true) {
    game_delete(g2);
    return false;
  }
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 8; j++) {
      int index = i * 8 + j;
      if (game_get_piece_shape(g2, i, j) != tabs2[index] ||
          game_get_piece_orientation(g2, i, j) != tabd2[index]) {
        game_delete(g2);
        return false;
      }
    }
  }
  game_delete(g2);
  /*--------------------------------------------------------------------------------------------------------*/
  shape tabs3[15];
  for (int i = 0; i < 15; i++) {
    shape s = rand() % NB_SHAPES;
    tabs3[i] = s;
  }
  direction tabd3[15];
  for (int i = 0; i < 15; i++) {
    direction d = rand() % NB_DIRS;
    tabd3[i] = d;
  }

  game g3 = game_new_ext(5, 3, tabs3, tabd3, true);
  if (game_nb_cols(g3) != 3 || game_nb_rows(g3) != 5 ||
      game_is_wrapping(g3) != true) {
    game_delete(g3);
    return false;
  }
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 3; j++) {
      int index = i * 3 + j;
      if (game_get_piece_shape(g3, i, j) != tabs3[index] ||
          game_get_piece_orientation(g3, i, j) != tabd3[index]) {
        game_delete(g3);
        return false;
      }
    }
  }
  game_delete(g3);
  return true;
}

static game create_random_game(uint rows, uint cols) {
    shape *tab_shape = malloc(rows * cols * sizeof(shape));
    direction *tab_direction = malloc(rows * cols * sizeof(direction));
   
    for (uint i = 0; i < rows * cols; i++) {
        tab_shape[i] = rand() % NB_SHAPES;
        tab_direction[i] = rand() % NB_DIRS;
    }

    game g = game_new_ext(rows, cols, tab_shape, tab_direction, true);

    free(tab_shape);
    free(tab_direction);

    return g;
}

static bool check_game_copy(game g, game copy) {
    if (game_nb_rows(g) != game_nb_rows(copy) || game_nb_cols(g) != game_nb_cols(copy)) {
        return false;
    }

    for (uint i = 0; i < game_nb_rows(g); i++) {
        for (uint j = 0; j < game_nb_cols(g); j++) {
            if (game_get_piece_shape(g, i, j) != game_get_piece_shape(copy, i, j) ||
                game_get_piece_orientation(g, i, j) != game_get_piece_orientation(copy, i, j)) {
                return false;
            }
        }
    }
    return true;
}

bool test_game_copy2(void) {
    game square_game = create_random_game(4, 4);
    game square_copy = game_copy(square_game);

    if (!check_game_copy(square_game, square_copy)) {
        game_delete(square_game);
        game_delete(square_copy);
        return false;
    }

    game_delete(square_game);
    game_delete(square_copy);

    game tall_game = create_random_game(6, 3);
    game tall_copy = game_copy(tall_game);

    if (!check_game_copy(tall_game, tall_copy)) {
        game_delete(tall_game);
        game_delete(tall_copy);
        return false;
    }

    game_delete(tall_game);
    game_delete(tall_copy);

    game wide_game = create_random_game(3, 6);
    game wide_copy = game_copy(wide_game);

    if (!check_game_copy(wide_game, wide_copy)) {
        game_delete(wide_game);
        game_delete(wide_copy);
        return false;
    }

    game_delete(wide_game);
    game_delete(wide_copy);

    return true;
}


int main(int arg, char *argc[]) {
  srand(time(NULL));
  bool ok = false;
  if (strcmp(argc[1], "dummy") == 0) {
    if (arg == 2) {
      ok = true;
    } else {
      ok = test_dummy();
    }
  } else if (strcmp(argc[1], "copy") == 0) {
    ok = test_game_copy();
  } else if (strcmp(argc[1], "set_orientation") == 0) {
    ok = test_game_set_piece_orientation();
  } else if (strcmp(argc[1], "get_orientation") == 0) {
    ok = test_game_get_piece_orientation();
  } else if (strcmp(argc[1], "reset_orientation") == 0) {
    ok = test_game_reset_orientation();
  } else if (strcmp(argc[1], "game_default") == 0) {
    ok = test_game_default();
  } else if (strcmp(argc[1], "has_half_edge") == 0) {
    ok = test_game_has_half_edge();
  } else if (strcmp(argc[1], "has_half_edge_Sborder") == 0) {
    ok = test_game_has_half_edge_Sborder();
  } else if (strcmp(argc[1], "has_half_edge_Cborder") == 0) {
    ok = test_game_has_half_edge_Cborder();
  } else if (strcmp(argc[1], "has_half_edge_Eborder") == 0) {
    ok = test_game_has_half_edge_Eborder();
  } else if (strcmp(argc[1], "has_half_edge_Tborder") == 0) {
    ok = test_game_has_half_edge_Tborder();
  } else if (strcmp(argc[1], "has_half_edge_EMborder") == 0) {
    ok = test_game_has_half_edge_EMborder();
  } else if (strcmp(argc[1], "has_half_edge_CRborder") == 0) {
    ok = test_game_has_half_edge_CRborder();
  } else if (strcmp(argc[1], "check_edge_south") == 0) {
    ok = test_game_check_edge_south();
  } else if (strcmp(argc[1], "check_edge_north") == 0) {
    ok = test_game_check_edge_north();
  } else if (strcmp(argc[1], "check_edge_east") == 0) {
    ok = test_game_check_edge_east();
  } else if (strcmp(argc[1], "check_edge_west") == 0) {
    ok = test_game_check_edge_west();
  } else if (strcmp(argc[1], "check_edge_border") == 0) {
    ok = test_game_check_edge_border();
  } else if (strcmp(argc[1], "won2") == 0) {
    ok = test_won2();
  } else if (strcmp(argc[1], "nb_rows") == 0) {
    ok = test_game_nb_rows();
  } else if (strcmp(argc[1], "nb_cols") == 0) {
    ok = test_game_nb_cols();
  } else if (strcmp(argc[1], "new_empty_ext") == 0) {
    ok = test_game_new_empty_ext();
  } else if (strcmp(argc[1], "new_ext_NULL") == 0) {
    ok = test_game_new_ext_NULL();
  } else if (strcmp(argc[1], "new_ext") == 0) {
    ok = test_game_new_ext();
  } else if (strcmp(argc[1], "wrapping_north") == 0) {
    ok = test_game_check_edge_wrapping_north();
  } else if (strcmp(argc[1], "wrapping_south") == 0) {
    ok = test_game_check_edge_wrapping_south();
  } else if (strcmp(argc[1], "copy2") == 0) {
    ok = test_game_copy2();
  }
  else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argc[1]);
    exit(EXIT_FAILURE);
  }

  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argc[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argc[1]);
    return EXIT_FAILURE;
  }
}
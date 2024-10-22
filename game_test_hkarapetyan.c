#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"

int test_dummy(){
  return EXIT_SUCCESS;
}

bool test_game_print(){
  cgame g = game_default();
  game_print(g);
  return true;
}

bool test_game_new(){
  return EXIT_SUCCESS;
}

bool test_game_delete_null(){
  game g = NULL;
  game_delete(g);  
  return true;  
}

bool test_game_delete(){
  cgame g1 = game_default();
  game g2 = game_copy(g1);
  game_delete(g2);
  return true;
}

bool test_game_won(){
  game g1 = game_default();
  game g2 = game_default_solution();
  bool test1 = game_won(g1);
  bool test2 = game_won(g2);
  return !test1 && test2;
}

bool test_game_set_piece_shape(void){
    game g = game_new_empty();
    shape newShape = EMPTY;
    game_set_piece_shape(g,0,0,newShape);

    if (game_get_piece_shape(g,0,0) != newShape){
        return false;
    }
    return true;
}

void usage(int argc, char *argv[]){
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]){

  if (argc == 1){
    usage(argc, argv);
  }

  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0){
    if (argc==2){
      ok = true;
    } else {
      ok = test_dummy();
    }
  } else if (strcmp("delete", argv[1]) == 0){
    ok = test_game_delete();
  } else if (strcmp("delete_null", argv[1]) == 0){
    ok = test_game_delete_null();
  } else if (strcmp("print", argv[1]) == 0){
    ok = test_game_print();
  } else if (strcmp("won", argv[1]) == 0){
    ok = test_game_won();
  } else if (strcmp("set_shape", argv[1]) == 0){
    ok = test_game_set_piece_shape();
  } else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  if (ok){
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "game_tools.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void help() {
  printf("- press 'c <i> <j> to rotate piece clockwise to square (i, j)\n");
  printf(
      "- press 'a <i> <j> to rotate piece anti clockwise to square (i, j)\n");
  printf("- press 'r' to shuffle game\n");
  printf("- press 'z' to cancel a move\n");
  printf("- press 'y' to restore a move\n");
  printf("- press 'q' to quit\n");
}

int main(int argc, char **argv) {
  srand(time(NULL));
  // pour debegage ajouter a Makefile -g
  game g;
  /*if (argc != 1) {
    g = game_load(argv[1]);
  } else {
    g = game_default();
  }
  while (!game_won(g)) {
    game_print(g);
    printf("? [h for help]\n");
    char move;
    if (scanf(" %c", &move) == 1) { // if cases for every move that can be
                                    // played
      if (move == 'h') {
        printf("action: help\n");
        help();
      } else if (move == 'r') {
        printf("action: restart\n");
        game_shuffle_orientation(g);
      } else if (move == 'z') {
        printf("action: cancel\n");
        game_undo(g);
      } else if (move == 'y') {
        printf("action: restore\n");
        game_redo(g);
      } else if (move == 'q') {
        printf("action: quit\n");
        printf("shame\n");
        break;
      } else if (move == 'c' || move == 'a') {
        int x, y;
        if (scanf("%d %d", &x, &y) == 2) {
          printf("action: play move '%c' into square (%d, %d)\n", move, x, y);
          if (move == 'c') {
            game_play_move(g, x, y, 1);
          }
          if (move == 'a') {
            game_play_move(g, x, y, -1);
          }
        }
      } else if (move == 's') {
        char character;
        char *filename = &character;

        if (scanf("%s", filename) == 1) {
          game_save(g, filename);
        }
      }
    }
  }
  if (game_won(g)) {
    game_print(g);
    printf("congratulation\n");
  }
  game_delete(g);*/
  
  g = game_random(30, 30, 0, 0, 0);
  game_shuffle_orientation(g);
  game_solve(g);
  return EXIT_SUCCESS;
}
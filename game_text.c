#include <stdio.h>
#include <stdlib.h>
#include <time.h>  

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

void help() {
  printf("actiion help\n");
  printf("- press 'c <i> <j> to rotate piece clockwise to square (i, j)\n");
  printf(
      "- press 'a <i> <j> to rotate piece anti clockwise to square (i, j)\n");
  printf("- press 'r' to shuffle game\n");
  printf("- press 'z' to cancel a move\n");
  printf("- press 'y' to restore a move\n");
  printf("- press 'q' to quit\n");
}

int main(void) {
  srand(time(NULL));
  // pour debegage ajouter a Makefile -g
  game g = game_default();
  while (!game_won(g)) {
    printf("movement: %d cancellable - %d restorable\n",
           sizeprev_history(g->log), sizenext_history(g->log));
    game_print(g);
    printf("[h for help]\n");
    char move;
    if (scanf(" %c", &move) == 1) {
      if (move == 'h') {
        help();
      } else if (move == 'r') {
        game_shuffle_orientation(g);
      } else if (move == 'z') {
        game_undo(g);
      } else if (move == 'y') {
        game_redo(g);
      } else if (move == 'q') {
        printf("shame\n");
        break;
      } else if (move == 'c' || move == 'a') {
        int x, y;
        if (scanf("%d %d", &x, &y) == 2) {
          if (move == 'c') {
            game_play_move(g, x, y, 1);
          }
          if (move == 'a') {
            game_play_move(g, x, y, -1);
          }
        }
      }
    }
  }
  game_print(g);
  if (game_won(g)) {
    printf("congratulation\n");
  } else {
    printf("shame\n");
  }
  game_delete(g);
  return EXIT_SUCCESS;
}
#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "game_tools.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {

  if (argc < 3) {
    fprintf(stderr,
            "Error: Insufficient number of arguments (%d instead of 2)\n",
            argc);
    fprintf(stderr, "Usage: %s <option> <input> <output>(optionnel)\n",
            argv[0]);
  }
  char *out_filename =
      (argc > 3) ? argv[3] : NULL; // THIS HAS BEEN CHANGED FROM 2 TO 3

  char *in_filename = argv[2];
  game game_to_solve = game_load(in_filename);

  char *option = argv[1];

  if (strcmp(option, "-c") == 0) {
    uint game_won_count = game_nb_solutions(game_to_solve);
    if (out_filename == NULL) {
      printf("%d\n", game_won_count);
    } else {
      FILE *flux = fopen(out_filename, "w");
      int res = fprintf(flux, "%u\n", game_won_count);
      if (res < 0)
        perror("fprintf failed");
      fclose(flux);
    }
    game_delete(game_to_solve);
    return EXIT_SUCCESS;
  }

  if (strcmp(option, "-s") == 0) {
    if ((game_solve(game_to_solve))) {
      if (out_filename == NULL) {
        game_print(game_to_solve);
      } else {
        game_save(game_to_solve, out_filename);
      }
      game_delete(game_to_solve);
      return EXIT_SUCCESS;
    } else {
      game_print(game_to_solve);
      game_delete(game_to_solve);
      return EXIT_FAILURE;
    }
  }
}
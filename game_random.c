#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "game_tools.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char **argv) {
  srand(time(NULL));
  if (argc < 7) {
    fprintf(stderr,
            "Error: Insufficient number of arguments (%d instead of 8)\n",
            argc);
    fprintf(stderr,
            "Usage: %s nb_rows nb_cols wrapping nb_empty nb_extra shuffle "
            "filename(optionnel)\n",
            argv[0]);
    return EXIT_FAILURE;
  }

  uint nb_rows = (uint)strtoul(argv[1], NULL, 10);

  uint nb_cols = (uint)strtoul(argv[2], NULL, 10);

  bool wrapping = (bool)strtoul(argv[3], NULL, 10);

  uint nb_empty = (uint)strtoul(argv[4], NULL, 10);

  uint nb_extra = (uint)strtoul(argv[5], NULL, 10);

  bool shuffle = (bool)strtoul(argv[6], NULL, 10);

  char *filename = argv[7];

  game g = game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);

  if (shuffle)
    game_shuffle_orientation(g);

  if (filename)
    game_save(g, filename);

  game_print(g);

  return EXIT_SUCCESS;
}
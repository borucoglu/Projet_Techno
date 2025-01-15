#ifndef game_struct
#define game_struct
#include "history.h"

struct game_s {
  shape *shapes; // one single array that stores the shape of every cell
  direction *orientations; // one single array that stores the orientation of
                           // every cell
  uint nb_rows; // number of lines 
  uint nb_cols; //number of columns
  bool wrapping; 
  history *log; //the history of the game
};
// to access the shape or orientation of cell (i,j): (shape or
// orientation)[i+DEFAULT_SIZE *j]

#endif
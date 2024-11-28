#ifndef game_struct
#define game_struct

struct game_s {
  shape *shapes; // one single array that stores the shape of every cell
  direction *orientations; // one single array that stores the orientation of
                           // every cell
  int size; // size of the game, this will be DEFAULT_SIZE*DEFAULT_SIZE
};
// to access the shape or orientation of cell (i,j): (shape or
// orientation)[i+DEFAULT_SIZE *j]

#endif
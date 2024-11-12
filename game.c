#include "game.h"


typedef struct game_s{
    shape shapes[DEFAULT_SIZE*DEFAULT_SIZE];
    direction directions[DEFAULT_SIZE*DEFAULT_SIZE];
    int size;
} game;



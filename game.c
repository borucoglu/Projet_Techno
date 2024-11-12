#include "game.h"


struct game_s{
    shape shapes[DEFAULT_SIZE*DEFAULT_SIZE];
    direction directions[DEFAULT_SIZE*DEFAULT_SIZE];
    int size;
};



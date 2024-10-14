#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"


bool test_dummy(){
    return EXIT_SUCCESS;
}


int main(int argc, char *argv[]){
    if(argc!=2 || strcmp(argv[1], "dummy") !=0 ){
        return EXIT_FAILURE;
    }

        return test_dummy();

}
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

int test_dummy(void){
    return EXIT_SUCCESS;
}

int main(int arg, char* argc[]){
    if (arg != 2 || strcmp(argc[1],"dummy") != 0){
        return EXIT_FAILURE;
    }
    return test_dummy();
}
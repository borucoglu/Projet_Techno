#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int test_dummy(){
    return EXIT_SUCCESS;
}

int main(int argc, char *argv[]){

  if (argc != 2 || strcmp("dummy", argv[1]) != 0){
    printf("test not found !\n");
    return EXIT_FAILURE;
  }
  return test_dummy();
}
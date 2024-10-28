#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"

bool test_dummy(void){
    return true;
}

bool test_game_new_empty(void){
    game g = game_new_empty();
    if(g==NULL){
        return false;
    }

    int size = DEFAULT_SIZE;
    int shape;
    int orientation;
    for(int i = 0;i<size;i++){
        for(int j = 0;j<size;j++){
        shape = game_get_piece_orientation(g,i,j);
        orientation = game_get_piece_orientation(g,i,j);
        if(shape != 0){
            printf("shape not empty");
            return false;
        }
        else if(orientation !=0){
            printf("orientation not north");
            return false;
        }
        }
    }
    game_delete(g);
    
    return true;
}


bool test_game_equal(){
    shape s[DEFAULT_SIZE * DEFAULT_SIZE] ;
    direction d[DEFAULT_SIZE * DEFAULT_SIZE];

    for(int i = 0; i<DEFAULT_SIZE * DEFAULT_SIZE;i++){
        s[i] = rand()%NB_SHAPES;
        d[i] = rand()%NB_DIRS;
    }

    game g1 = game_new(s,d);
    game g2 = game_copy(g1);
    bool tester = game_equal(g1,g2,false); //two equal games
    if(tester != true){
        printf("can't detect when true");
        return false;
    }
    
    game_play_move(g1,0,0,1);
    tester = game_equal(g1,g2,false); // two equal games except the orientation of 0,0
    if(tester!=false){
        printf("can't detect difference on case 0,0");
        return false;
    }

    tester = game_equal(g1,g2,true); //same two games but ignoring orientation so should be true;
    if(tester != true){
        printf("issue with ignoring orientation");
        return false;
    }

    shape s2[DEFAULT_SIZE * DEFAULT_SIZE];
    direction d2[DEFAULT_SIZE * DEFAULT_SIZE];
 
    for(int i =0;i<DEFAULT_SIZE * DEFAULT_SIZE;i++){
        s[i] = rand()%(NB_SHAPES-1);
        d[i] = rand()%(NB_DIRS-1);
        s2[i] = NB_SHAPES-1;
        d2[i] = NB_DIRS -1;
    }
    //testing the case where 2 games are completely different s and d exclude the last element of shape and direction respectively, 
    //s2 and d2 include only that one excluded element

    g1 = game_new(s,d);
    g2 = game_new(s2,d2);
    if((game_equal(g1,g2,true)!=false) || (game_equal(g1,g2,false)!=false)){
        return false;
    }

    g2 = game_new(s2,d); //to make sure it's not just checking the direction when ignore direction is false
    if(game_equal(g1,g2,false)!= false){
        return false;
    }

    game_delete(g1);
    game_delete(g2);
    return true;

}

bool test_game_get_piece_shape(){
    game g = game_new_empty();
    
    for(int i = 0; i<DEFAULT_SIZE;i++){
        for(int j =0; j<DEFAULT_SIZE;j++){
            if (game_get_piece_shape(g,i,j) != EMPTY){
                return false;
            }
            int rand_shape = rand()%5;
            game_set_piece_shape(g,i,j,rand_shape);
            if(game_get_piece_shape(g,i,j)!= rand_shape){
                return false;
            }

        }
    }
    return true;
   
}

bool test_game_play_move(){                    
    int size = DEFAULT_SIZE * DEFAULT_SIZE;
    shape sizes[size];
    direction directions[size];
    for(int i =0;i<size;i++){
        sizes[i] = rand()%NB_SHAPES;
        directions[i] = rand()%NB_DIRS;
    }

    game g = game_new(sizes,directions);

    int num = 0;
    direction prev = 0;

    for(int i=0; i<DEFAULT_SIZE; i++){
        for(int j =0;j<DEFAULT_SIZE;j++){
            num = rand()%4;
            prev = game_get_piece_orientation(g,i,j); 

            game_play_move(g,i,j,num);
            direction n = num;
            if(game_get_piece_orientation(g,i,j)!= (prev + n)%4){
                
                return false;
            }

            num = -1*num;
            game_play_move(g,i,j,num);
            
            if(game_get_piece_orientation(g,i,j)!= prev) {
                return false;
            }
        }

    }
    return true;
}



int main(int argc, char *argv[]){
    if(argc!=2 ){
        return EXIT_FAILURE;
    }
    bool ok = false;

    if(strcmp("dummy",argv[1]) == 0){
        ok = test_dummy();
    }
    else if(strcmp("game_new_empty",argv[1])==0){
        ok = test_game_new_empty();
    }
    else if(strcmp("game_equal", argv[1]) == 0){
        ok = test_game_equal();
    }
    else if(strcmp("game_get_piece_shape",argv[1]) == 0){
        ok = test_game_get_piece_shape();
    }
    else if(strcmp("game_play_move", argv[1])==0){
        ok = test_game_play_move();
    }

    else{
        fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
        exit(EXIT_FAILURE);
    }

    if(ok){
        fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
        return EXIT_SUCCESS;
    }
    else{
        fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
        return EXIT_FAILURE;
    }

}
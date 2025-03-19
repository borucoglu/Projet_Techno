// SDL2 Demo by aurelien.esnard@u-bordeaux.fr

#include "game_model.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h> // required to load transparent texture from PNG
#include <SDL2/SDL_ttf.h>   // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/* **************************************************************** */

#define PIXEL_X 100
#define PIXEL_Y 100
#define BACKGROUND "res/background.png"
#define MARIO "res/mario.png"
#define CAPIBARA "res/capibara.png"
#define PIXEL "res/pixel.png"
#define shape_TEE "res/tyrex.jpg"
#define shape_SEGMENT "res/serpend.png"
#define shape_ENDPOINT "res/elephant.jpg"
#define shape_CROSS "res/canard.jpg"

/* **************************************************************** */


struct Env_t {
  game g;
  SDL_Texture *background;
  SDL_Texture *segment;
  SDL_Texture *corner;
  SDL_Texture *cross;
  SDL_Texture *endpoint;
  SDL_Texture *tee;
  SDL_Rect *square_rect;
  double *square_angle;
  SDL_Texture *button_north_texture;
  SDL_Rect menu;
  SDL_Rect shuffle;
  SDL_Rect solve;
  SDL_Rect undo;
  SDL_Rect redo;
  SDL_Rect quit;
};

/* **************************************************************** */

Env *init(SDL_Window *win, SDL_Renderer *ren, game g) {
    Env *env = malloc(sizeof(struct Env_t));

    env->g = g;
    uint nb_cases = game_nb_cols(g) * game_nb_rows(g);

    env->square_rect = malloc(nb_cases * sizeof(SDL_Rect));
    env->square_angle = malloc(nb_cases * sizeof(double));

   
    for (uint i = 0; i < nb_cases; i++) {
        env->square_angle[i] = 0;
    }

    //textures
    env->background = IMG_LoadTexture(ren, BACKGROUND);
    if (!env->background)
        ERROR("IMG_LoadTexture: %s\n", BACKGROUND);

    env->corner = IMG_LoadTexture(ren, "res/capibara.png");
    if (!env->corner)
        ERROR("IMG_LoadTexture: %s\n", "res/capibara.png");
    
    env->tee = IMG_LoadTexture(ren, shape_TEE);
    if (!env->corner)
        ERROR("IMG_LoadTexture: %s\n", shape_TEE);
      
    env->segment = IMG_LoadTexture(ren, shape_SEGMENT);
    if (!env->corner)
        ERROR("IMG_LoadTexture: %s\n", shape_SEGMENT);

    env->endpoint = IMG_LoadTexture(ren, shape_ENDPOINT);
    if (!env->corner)
        ERROR("IMG_LoadTexture: %s\n", shape_ENDPOINT);
      
    env->cross = IMG_LoadTexture(ren, shape_CROSS);
    if (!env->corner)
        ERROR("IMG_LoadTexture: %s\n", shape_CROSS);

    env->button_north_texture = IMG_LoadTexture(ren, PIXEL);
    if (!env->button_north_texture)
        ERROR("IMG_LoadTexture: %s\n", PIXEL);
    return env;
}


/* **************************************************************** */


void render(game g,SDL_Window *win, SDL_Renderer *ren, Env *env) {
    int win_width, win_height;
    SDL_GetWindowSize(win, &win_width, &win_height);

    int nb_cols = game_nb_cols(env->g);
    int nb_rows = game_nb_rows(env->g);
    int nb_cases = nb_cols * nb_rows;

    int img_size = win_width / (2 * nb_cols);
    int space = 0;

    int total_width = nb_cols * (img_size + space) - space;
    int total_height = nb_rows * (img_size + space) - space;
    int start_x = (win_width - total_width) / 2;
    int start_y = (win_height - total_height) / 2;

    for (int i = 0; i < nb_cases; i++) {
        int row = i / nb_cols;
        int col = i % nb_cols;

        env->square_rect[i].x = start_x + col * (img_size + space);
        env->square_rect[i].y = start_y + row * (img_size + space);
        env->square_rect[i].w = img_size;
        env->square_rect[i].h = img_size;
    }

    
    SDL_RenderCopy(ren, env->background, NULL, NULL);


    for (int i = 0; i < nb_cases; i++) {
        int row = i / nb_cols;
        int col = i % nb_cols;
        if (game_get_piece_shape(g, row,  col) == TEE){
          SDL_RenderCopyEx(ren, env->tee, NULL, &env->square_rect[i], 
                         env->square_angle[i], NULL, SDL_FLIP_NONE);
        }
        else if (game_get_piece_shape(g, row, col) == SEGMENT){
          SDL_RenderCopyEx(ren, env->segment, NULL, &env->square_rect[i], 
                         env->square_angle[i], NULL, SDL_FLIP_NONE);
        }
        else if (game_get_piece_shape(g, row, col) == ENDPOINT){
          SDL_RenderCopyEx(ren, env->endpoint, NULL, &env->square_rect[i], 
                         env->square_angle[i], NULL, SDL_FLIP_NONE);
        }
         else if (game_get_piece_shape(g, row, col) == CROSS){
          SDL_RenderCopyEx(ren, env->cross, NULL, &env->square_rect[i], 
                         env->square_angle[i], NULL, SDL_FLIP_NONE);
        }
        else{
           SDL_RenderCopyEx(ren, env->corner, NULL, &env->square_rect[i], 
                         env->square_angle[i], NULL, SDL_FLIP_NONE);
        }
    }

    int button_width = round(total_width / 3);

    env->menu.x = start_x;
    env->menu.y = start_y + total_height;
    env->menu.w = (total_width) / 3;
    env->menu.h = img_size / 2;
    SDL_RenderCopy(ren, env->button_north_texture, NULL, &env->menu);

    env->shuffle.x = start_x + button_width;
    env->shuffle.y = start_y + total_height;
    env->shuffle.w = (total_width) / 3;
    env->shuffle.h = img_size / 2;
    SDL_RenderCopy(ren, env->button_north_texture, NULL, &env->shuffle);

    env->solve.x = start_x + 2*button_width;
    env->solve.y = start_y + total_height;
    env->solve.w = (total_width) / 3;
    env->solve.h = img_size / 2;
    SDL_RenderCopy(ren, env->button_north_texture, NULL, &env->solve);

    env->undo.x = start_x;
    env->undo.y = start_y + total_height + img_size/2;
    env->undo.w = (total_width) / 3;
    env->undo.h = img_size / 2;
    SDL_RenderCopy(ren, env->button_north_texture, NULL, &env->undo);

    env->redo.x = start_x + button_width;
    env->redo.y = start_y + total_height + img_size/2;
    env->redo.w = (total_width) / 3;
    env->redo.h = img_size / 2;
    SDL_RenderCopy(ren, env->button_north_texture, NULL, &env->redo);

    env->quit.x = start_x + 2*button_width;
    env->quit.y = start_y + total_height + img_size/2;
    env->quit.w = (total_width) / 3;
    env->quit.h = img_size / 2;
    SDL_RenderCopy(ren, env->button_north_texture, NULL, &env->quit);

}


/* **************************************************************** */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
    if (e->type == SDL_QUIT) {
        return true;
    }

    if (e->type == SDL_MOUSEBUTTONDOWN) {
        int mouse_x = e->button.x;
        int mouse_y = e->button.y;
        int nb_cases = game_nb_cols(env->g) * game_nb_rows(env->g);

        for (int i = 0; i < nb_cases; i++) {
            SDL_Rect rect = env->square_rect[i];
            if (mouse_x >= rect.x && mouse_x <= rect.x + rect.w &&
                mouse_y >= rect.y && mouse_y <= rect.y + rect.h) {
                
                if (e->button.button == SDL_BUTTON_LEFT) {
                    env->square_angle[i] += 90;
                } else if (e->button.button == SDL_BUTTON_RIGHT) {
                    env->square_angle[i] -= 90;
                }

                if (env->square_angle[i] >= 360) {
                    env->square_angle[i] = 0;
                } else if (env->square_angle[i] < 0) {
                    env->square_angle[i] = 270;
                }
                
                break;
            }
        }
    }

    return false;
}


/* **************************************************************** */

void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  /* PUT YOUR CODE HERE TO CLEAN MEMORY */

  free(env);
}

/* **************************************************************** */

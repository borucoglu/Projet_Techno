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

/* **************************************************************** */


struct Env_t {
  game g;
  SDL_Texture *background;
  SDL_Texture *square;
  SDL_Rect *square_rect;
  double *square_angle;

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

    env->square = IMG_LoadTexture(ren, "res/capibara.png");
    if (!env->square)
        ERROR("IMG_LoadTexture: %s\n", "res/capibara.png");

    return env;
}


/* **************************************************************** */

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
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
        SDL_RenderCopyEx(ren, env->square, NULL, &env->square_rect[i], 
                         env->square_angle[i], NULL, SDL_FLIP_NONE);
    }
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

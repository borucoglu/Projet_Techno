// SDL2 Demo by aurelien.esnard@u-bordeaux.fr

#include "game_model.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>  // required to load transparent texture from PNG
#include <SDL2/SDL_ttf.h>    // required to use TTF fonts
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

struct point_t{
    int x, y;
};

typedef struct point_t point;

static point* create_point(int x, int y){
  point* p = malloc(sizeof(struct point_t));
  p->x = x, p->y = y;
  return p;
}

/*static void delete_point(point* p){
  if (!p) free(p);
}

static int get_point_x(point* p){
  return p->x;
}

static int get_point_y(point* p){
  return p->y;
}

static void modify_point(point* p, int x, int y){
  p->x = x, p->y = y;
}*/

struct Env_t {
  game g;
  SDL_Texture* background;
  point** cases_coordinates;
  SDL_Texture** cases_background;
  point** buttons_coordinates;
  SDL_Texture** buttons_background;
};

/* **************************************************************** */

Env *init(SDL_Window *win, SDL_Renderer *ren, game g) {
  Env *env = malloc(sizeof(struct Env_t));

  int win_height, win_width;
  SDL_GetWindowSize(win, &win_width, &win_height);

  env->g = g;
  uint nb_cases = game_nb_cols(g) * game_nb_rows(g);
  
  env->background = IMG_LoadTexture(ren, BACKGROUND);
  if (!env->background) ERROR("IMG_LoadTexture: %s\n", BACKGROUND);

  env->cases_coordinates = malloc(nb_cases * sizeof(struct point_t));
  env->cases_background = malloc(nb_cases * sizeof(SDL_Texture*));
  for (uint i = 0; i < game_nb_rows(g); i++){
    for (uint j = 0; j < game_nb_cols(g); j++){
      env->cases_coordinates[i*game_nb_cols(g)+j] = create_point(i*PIXEL_X, j*PIXEL_Y);
      env->cases_background[i*game_nb_cols(g)+j] = IMG_LoadTexture(ren, MARIO);
      if (!env->cases_background[i*game_nb_cols(g)+j]) ERROR("IMG_LoadTexture: %s\n", MARIO);
    }
  }
  
  env->buttons_coordinates = malloc(10 * sizeof(struct point_t));
  env->buttons_background = malloc(10 * sizeof(SDL_Texture*));
  for (uint i = 0; i < 10; i++){
    env->buttons_coordinates[i] = create_point(i*100, (win_height - 100));
    printf("X is %d and Y is %d\n", env->buttons_coordinates[i]->x, env->buttons_coordinates[i]->y);
    env->buttons_background[i] = IMG_LoadTexture(ren, CAPIBARA);
    if (!env->buttons_background[i]) ERROR("IMG_LoadTexture: %s\n", CAPIBARA);
  }
  
  return env;
}

/* **************************************************************** */

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) { 
  SDL_Rect rect;

  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  SDL_RenderCopy(ren, env->background, NULL, NULL);

  for (uint i = 0; i < game_nb_rows(env->g); i++){
    for (uint j = 0; j < game_nb_cols(env->g); j++){
      SDL_QueryTexture(env->cases_background[i+game_nb_cols(env->g)+j], NULL, NULL, &rect.w, &rect.h);
      rect.x = env->cases_coordinates[i*game_nb_cols(env->g)+j]->x + w / 4;
      rect.y = env->cases_coordinates[i*game_nb_cols(env->g)+j]->y + rect.h;
      SDL_RenderCopy(ren, env->cases_background[i+game_nb_cols(env->g)+j], NULL, &rect);
    }
  }

  for (uint i = 0; i < 10; i++){
    SDL_QueryTexture(env->buttons_background[i], NULL, NULL, &rect.w, &rect.h);
    rect.x = env->buttons_coordinates[i]->x;
    rect.y = env->buttons_coordinates[i]->y;
    rect.w = rect.w/2;
    rect.h = rect.h/2;
    SDL_RenderCopy(ren, env->buttons_background[i], NULL, &rect);
  }
  
}

/* **************************************************************** */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  if (e->type == SDL_QUIT) {
    return true;
  }

  /* PUT YOUR CODE HERE TO PROCESS EVENTS */

  return false;
}

/* **************************************************************** */

void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  /* PUT YOUR CODE HERE TO CLEAN MEMORY */

  free(env);
}

/* **************************************************************** */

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
  printf("qslfdjlqdg\n");
  Env *env = malloc(sizeof(struct Env_t));
  printf("Number 0\n");
  int win_height, win_width;
  SDL_GetWindowSize(win, &win_width, &win_height);
  printf("Number 1\n");
  env->g = g;
  uint nb_cases = game_nb_cols(g) * game_nb_rows(g);
  
  env->background = IMG_LoadTexture(ren, BACKGROUND);
  if (!env->background) ERROR("IMG_LoadTexture: %s\n", BACKGROUND);
  printf("Number 2\n");

  env->cases_coordinates = malloc(5 * sizeof(struct point_t));
  env->cases_background = malloc(5 * sizeof(SDL_Texture*));
  for (uint i = 0; i < 5; i++){
    printf("Start\n");
    env->cases_coordinates[i] = create_point(i+PIXEL_X, i+PIXEL_Y);
    env->cases_background[i] = IMG_LoadTexture(ren, MARIO);
    if (!env->cases_background[i]) ERROR("IMG_LoadTexture: %s\n", BACKGROUND);
    printf("Finis\n");
  }
  printf("Number 3\n");
  env->buttons_coordinates = malloc(10 * sizeof(struct point_t));
  env->buttons_background = malloc(10 * sizeof(SDL_Texture*));
  for (uint i = 0; i < 10; i++){
    env->buttons_coordinates[i] = create_point(i*100, i*(win_height - 100));
    env->buttons_background[i] = IMG_LoadTexture(ren, BACKGROUND);
    if (!env->buttons_background[i]) ERROR("IMG_LoadTexture: %s\n", BACKGROUND);
  }
  printf("Number 4\n");
  return env;
}

/* **************************************************************** */

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) { 
  SDL_Rect rect;

  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  SDL_RenderCopy(ren, env->background, NULL, NULL);

  SDL_QueryTexture(env->cases_background[0], NULL, NULL, &rect.w, &rect.h);
  rect.x = w / 2;
  rect.y = h / 2;
  printf("%d and %d", rect.x, rect.y);
  SDL_RenderCopy(ren, env->cases_background[0], NULL, &rect);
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

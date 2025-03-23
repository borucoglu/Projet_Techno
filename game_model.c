// SDL2 Demo by aurelien.esnard@u-bordeaux.fr

#include "game_model.h"
#include "history.h"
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
#define NB_INTERACTIONS 11

#define IMG_MENU "res/ImagesButtons/Menu.png"
#define IMG_QUIT "res/ImagesButtons/Quit.png"
#define IMG_RANDOM "res/ImagesButtons/Random.png"
#define IMG_SHUFFLE "res/ImagesButtons/Shuffle.png"
#define IMG_SOLVE "res/ImagesButtons/Solve.png"
#define IMG_REDO "res/ImagesButtons/Redo.png"
#define IMG_UNDO "res/ImagesButtons/Undo.png"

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
  SDL_KeyCode *key_settings;
  uint current_pos;
  SDL_Texture *texture_menu;
  SDL_Texture *texture_random;
  SDL_Texture *texture_shuffle;
  SDL_Texture *texture_solve;
  SDL_Texture *texture_undo;
  SDL_Texture *texture_redo;
  SDL_Texture *texture_quit;
  SDL_Rect* menu;
  SDL_Rect* random;
  SDL_Rect* shuffle;
  SDL_Rect* solve;
  SDL_Rect* undo;
  SDL_Rect* redo;
  SDL_Rect* quit;
};

typedef enum moves_s {
  UP,
  RIGHT,
  DOWN,
  LEFT,
  ROT_RIGHT,
  ROT_LEFT,
  UNDO,
  REDO,
  SHUFFLE,
  QUIT,
  MENU,
} moves;

const SDL_KeyCode default_keys[NB_INTERACTIONS] = {
    SDLK_UP, SDLK_RIGHT, SDLK_DOWN, SDLK_LEFT,   SDLK_e, SDLK_a,
    SDLK_u,  SDLK_r,     SDLK_s,    SDLK_ESCAPE, SDLK_m};

/* **************************************************************** */

Env *init(SDL_Window *win, SDL_Renderer *ren, game g) {
  Env *env = malloc(sizeof(struct Env_t));

  env->g = g;
  uint nb_cases = game_nb_cols(g) * game_nb_rows(g);

  env->square_rect = malloc(nb_cases * sizeof(SDL_Rect));
  env->square_angle = malloc(nb_cases * sizeof(double));
  env->menu = malloc(sizeof(SDL_Rect));
  env->shuffle = malloc(sizeof(SDL_Rect));
  env->random = malloc(sizeof(SDL_Rect));
  env->solve = malloc(sizeof(SDL_Rect));
  env->undo = malloc(sizeof(SDL_Rect));
  env->redo = malloc(sizeof(SDL_Rect));
  env->quit = malloc(sizeof(SDL_Rect));
  for (uint i = 0; i < nb_cases; i++) {
    env->square_angle[i] = 0;
  }

  // textures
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
    ERROR("IMG_LoadTexture:m mo %s\n", shape_ENDPOINT);

  env->cross = IMG_LoadTexture(ren, shape_CROSS);
  if (!env->corner)
    ERROR("IMG_LoadTexture: %s\n", shape_CROSS);

  env->key_settings =
      (SDL_KeyCode *)malloc(sizeof(SDL_KeyCode) * NB_INTERACTIONS);
  for (int i = 0; i < NB_INTERACTIONS; i++) {
    env->key_settings[i] = default_keys[i];
  }
  env->current_pos = 0;
  
  env->texture_menu = IMG_LoadTexture(ren, IMG_MENU);
  if (!env->texture_menu)
    ERROR("IMG_LoadTexture: %s\n", IMG_MENU);

  env->texture_shuffle = IMG_LoadTexture(ren, IMG_SHUFFLE);
  if (!env->texture_shuffle)
    ERROR("IMG_LoadTextue: %s\n", IMG_SHUFFLE);

  env->texture_undo = IMG_LoadTexture(ren, IMG_UNDO);
  if (!env->texture_menu)
    ERROR("IMG_LoadTexture: %s\n", IMG_UNDO);

  env->texture_redo = IMG_LoadTexture(ren, IMG_REDO);
  if (!env->texture_menu)
    ERROR("IMG_LoadTexture: %s\n", IMG_REDO);

  env->texture_random = IMG_LoadTexture(ren, IMG_RANDOM);
  if (!env->texture_menu)
    ERROR("IMG_LoadTexture: %s\n", IMG_RANDOM);

  env->texture_solve = IMG_LoadTexture(ren, IMG_SOLVE);
  if (!env->texture_menu)
    ERROR("IMG_LoadTexture: %s\n", IMG_SOLVE);

  env->texture_quit = IMG_LoadTexture(ren, IMG_QUIT);
  if (!env->texture_quit)
    ERROR("IMG_LoadTexture: %s\n", IMG_QUIT);
  return env;
}

/* **************************************************************** */

static void draw_highlight(SDL_Renderer *ren, SDL_Rect *rect, int thickness) {
    // Couleur
    int r = 255, g = 255, b = 0;  

    for (int i = 0; i < thickness; i++) {
        int alpha = 255 - (i * 20);
        if (alpha < 0) alpha = 0;

        SDL_SetRenderDrawColor(ren, r, g, b, alpha);

        SDL_Rect outline = {rect->x - i, rect->y - i, rect->w + 2 * i, rect->h + 2 * i};
        SDL_RenderDrawRect(ren, &outline);
    }

    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
}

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
    int row = i / nb_cols;
    int col = i % nb_cols;
    env->square_angle[i] = game_get_piece_orientation(env->g,row,col) * 90.0;
    if (game_get_piece_shape(env->g, row, col) == TEE) {
      SDL_RenderCopyEx(ren, env->tee, NULL, &env->square_rect[i],
                       env->square_angle[i], NULL, SDL_FLIP_NONE);
    } else if (game_get_piece_shape(env->g, row, col) == SEGMENT) {
      SDL_RenderCopyEx(ren, env->segment, NULL, &env->square_rect[i],
                       env->square_angle[i], NULL, SDL_FLIP_NONE);
    } else if (game_get_piece_shape(env->g, row, col) == ENDPOINT) {
      SDL_RenderCopyEx(ren, env->endpoint, NULL, &env->square_rect[i],
                       env->square_angle[i], NULL, SDL_FLIP_NONE);
    } else if (game_get_piece_shape(env->g, row, col) == CROSS) {
      SDL_RenderCopyEx(ren, env->cross, NULL, &env->square_rect[i],
                       env->square_angle[i], NULL, SDL_FLIP_NONE);
    } else {
      SDL_RenderCopyEx(ren, env->corner, NULL, &env->square_rect[i],
                       env->square_angle[i], NULL, SDL_FLIP_NONE);
    }  
  }

  int button_width_first = round(total_width / 4);
  int button_width_second = round(total_width / 3);

  env->undo->x = start_x;
  env->undo->y = start_y + total_height;
  env->undo->w = (total_width) / 4;
  env->undo->h = img_size / 2;
  SDL_RenderCopy(ren, env->texture_undo, NULL, env->undo);

  env->redo->x = start_x + button_width_first;
  env->redo->y = start_y + total_height;
  env->redo->w = (total_width) / 4;
  env->redo->h = img_size / 2;
  SDL_RenderCopy(ren, env->texture_redo, NULL, env->redo);

  env->shuffle->x = start_x + 2 * button_width_first;
  env->shuffle->y = start_y + total_height;
  env->shuffle->w = (total_width) / 4;
  env->shuffle->h = img_size / 2;
  SDL_RenderCopy(ren, env->texture_shuffle, NULL, env->shuffle);

  env->menu->x = start_x + 3 * button_width_first;
  env->menu->y = start_y + total_height;
  env->menu->w = (total_width) / 4;
  env->menu->h = img_size / 2;
  SDL_RenderCopy(ren, env->texture_menu, NULL, env->menu);

  env->random->x = start_x;
  env->random->y = start_y + total_height + img_size / 2;
  env->random->w = (total_width) / 3;
  env->random->h = img_size / 2;
  SDL_RenderCopy(ren, env->texture_random, NULL, env->random);

  env->solve->x = start_x + button_width_second;
  env->solve->y = start_y + total_height + img_size / 2;
  env->solve->w = (total_width) / 3;
  env->solve->h = img_size / 2;
  SDL_RenderCopy(ren, env->texture_solve, NULL, env->solve);

  env->quit->x = start_x + 2 * button_width_second;
  env->quit->y = start_y + total_height + img_size / 2;
  env->quit->w = (total_width) / 3;
  env->quit->h = img_size / 2;
  SDL_RenderCopy(ren, env->texture_quit, NULL, env->quit);

  draw_highlight(ren, &env->square_rect[env->current_pos],3);
}

/* **************************************************************** */

static void execute_move(Env *env, moves pressed_key) {
  printf("%d %d\n", pressed_key, env->key_settings[pressed_key]);

  int nb_cols = game_nb_cols(env->g);
  int nb_rows = game_nb_rows(env->g);
  uint i = env->current_pos / nb_cols;
  uint j = env->current_pos % nb_cols;
  uint inext;
  uint jnext;
  if (pressed_key < 4) {
    bool move =
        game_get_ajacent_square(env->g, i, j, pressed_key, &inext, &jnext);
    if (move) {

      env->current_pos = inext * nb_cols + jnext;
      printf("i: %d  j: %d \n inext :%d jnext: %d\n positin: %d\n", i, j, inext,
             jnext, env->current_pos);
    }
    return;
  }

  switch (pressed_key) {
  case ROT_RIGHT:
    printf("%d %d %d\n", i, j, env->current_pos);
    game_play_move(env->g, i, j, 1);
    env->square_angle[env->current_pos] =
        90.0 * game_get_piece_orientation(env->g, i, j);
    break;
  case ROT_LEFT:
    game_play_move(env->g, i, j, -1);
    env->square_angle[env->current_pos] =
        90.0 * game_get_piece_orientation(env->g, i, j);
    break;
  case UNDO:
    game_undo(env->g);
    for (int i = 0; i < nb_cols; i++) {
      for (int j = 0; j < nb_rows; j++) {
        env->square_angle[i * nb_cols + j] =
            90.0 * game_get_piece_orientation(env->g, i, j);
      }
    }
    /*
      turn *last_move = last_move_history(game_get_hist(env->g));
      if (last_move) {
        int pos_i = last_move->i;
        int pos_j = last_move->j;
        game_undo(env->g);
        env->square_angle[pos_i * nb_cols + pos_j] =
            90.0 * game_get_piece_orientation(env->g, pos_i, pos_j);
      }*/
    break;
  case REDO:
    game_redo(env->g);
    for (int i = 0; i < nb_cols; i++) {
      for (int j = 0; j < nb_rows; j++) {
        env->square_angle[i * nb_cols + j] =
            90.0 * game_get_piece_orientation(env->g, i, j);
      }
    }
    /*
      turn *next_move = next_move_history(get_game_hist(env->g));
      if (next_move) {
        int pos_i = next_move->i;
        int pos_j = next_move->j;
        game_redo(env->g);
        env->square_angle[pos_i * nb_cols + pos_j] =
            90.0 * game_get_piece_orientation(env->g, pos_i, pos_j);
      }*/
    break;
  case SHUFFLE:
    game_shuffle_orientation(env->g);
    for (int i = 0; i < nb_cols; i++) {
      for (int j = 0; j < nb_rows; j++) {
        env->square_angle[i * nb_cols + j] =
            90.0 * game_get_piece_orientation(env->g, i, j);
      }
    }
    break;
  case QUIT:
    return;
  case MENU:
    return;
  default:
    return;
  }
}

static void detect_execute_action(Env *env, int x, int y){
    int nb_cols = game_nb_cols(env->g);
    int nb_rows = game_nb_rows(env->g);
    int button_y = y / (env->undo->y + env->undo->h);
    int button_x;
    switch (button_y){
    case 0:
      button_x = (x-env->undo->x) / (env->undo->w);
      switch (button_x){
      case 0:
        game_undo(env->g);
        for (int i = 0; i < nb_cols; i++) {
          for (int j = 0; j < nb_rows; j++) {
            env->square_angle[i * nb_cols + j] =
                90.0 * game_get_piece_orientation(env->g, i, j);
          }
        }
        break;
      case 1:
        game_redo(env->g);
        for (int i = 0; i < nb_cols; i++) {
          for (int j = 0; j < nb_rows; j++) {
            env->square_angle[i * nb_cols + j] =
                90.0 * game_get_piece_orientation(env->g, i, j);
          }
        }
        break;
      case 2:
        game_shuffle_orientation(env->g);
        break;
      case 3:
        printf("Menu\n");
        break;
      default:
        break;
      }
      break;
    case 1:
      button_x = (x-env->random->x) / (env->random->w);
      switch (button_x){
      case 0:
        //env->g = game_random()
        printf("Random\n");
        break;
      case 1:
        game_solve(env->g);
        printf("Solve\n");
        break;
      case 2:
        printf("Quit\n");
        break;
      default:
        break;
      }
    default:
      break;
    }
}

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
        int x = i / game_nb_cols(env->g);
        int y = i % game_nb_cols(env->g);
        env->current_pos = i;
        if (e->button.button == SDL_BUTTON_LEFT) {
          game_play_move(env->g, x, y, -1);
          env->square_angle[i] =
              90.0 * game_get_piece_orientation(env->g, x, y);
        } else if (e->button.button == SDL_BUTTON_RIGHT) {
          game_play_move(env->g, x, y, 1);
          env->square_angle[i] =
              90.0 * game_get_piece_orientation(env->g, x, y);
        }

        break;
      }
    }

    SDL_Rect buttons_area;
    buttons_area.x = env->undo->x;
    buttons_area.y = env->undo->y;
    buttons_area.w = env->quit->x + env->quit->w;
    buttons_area.h = env->quit->y + env->quit->h;
    if (mouse_x >= buttons_area.x && mouse_x <= buttons_area.w &&
      mouse_y >= buttons_area.y && mouse_y <= buttons_area.h){
        detect_execute_action(env, mouse_x, mouse_y);
      }
  }
  if (e->type == SDL_KEYDOWN) {
    if (e->key.keysym.sym == env->key_settings[QUIT]) {
      return true;
    }
    for (moves i = UP; i < NB_INTERACTIONS; i++) {
      if (e->key.keysym.sym == env->key_settings[i]) {
        execute_move(env, (uint)i);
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

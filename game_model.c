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
#define BACKGROUND "res/sable.png"
#define MenuBACKGROUND "res/MenuBackground.png"
#define SettingsBACKGROUND "res/SettingsBack.png"
#define MARIO "res/mario.png"
#define CAPIBARA "res/capibara.png"
#define PIXEL "res/pixel.png"
#define shape_TEE "res/drawings/tee.jpeg"
#define shape_SEGMENT "res/drawings/segment.jpeg"
#define shape_ENDPOINT "res/drawings/endpoint.jpeg"
#define shape_CROSS "res/drawings/cross.jpeg"
#define shape_CORNER "res/drawings/corner.jpeg"
// number of different possible interactions with the game :
#define NB_INTERACTIONS 11

#define IMG_SHUFFLE "res/ImagesButtons/Shuffle.png"
#define IMG_SOLVE "res/ImagesButtons/Solve.png"
#define IMG_REDO "res/ImagesButtons/Redo.png"
#define IMG_UNDO "res/ImagesButtons/Undo.png"

#define IMG_MENU "res/ImagesIcons/Menu.png"
#define IMG_SETTINGS "res/ImagesIcons/Settings.png"
#define IMG_QUIT "res/ImagesIcons/Exit.png"

#define NUM_SAVES 3

#define MIN(a, b) ((a) < (b) ? (a) : (b))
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
  SDL_Keycode *key_settings;
  uint current_pos;
  SDL_Texture *texture_menu;
  SDL_Texture *texture_shuffle;
  SDL_Texture *texture_solve;
  SDL_Texture *texture_undo;
  SDL_Texture *texture_redo;
  SDL_Texture *texture_quit;
  SDL_Texture *texture_settings;
  SDL_Rect *menu;
  SDL_Rect *shuffle;
  SDL_Rect *solve;
  SDL_Rect *undo;
  SDL_Rect *redo;
  SDL_Rect *quit;
  SDL_Rect *settings;
};

/**
 * @brief enum of different possible interactions
 * @details useful for letting player customize their buttons but this is not
 * implemented
 */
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

const SDL_Keycode default_keys[NB_INTERACTIONS] = {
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
  env->solve = malloc(sizeof(SDL_Rect));
  env->undo = malloc(sizeof(SDL_Rect));
  env->redo = malloc(sizeof(SDL_Rect));
  env->quit = malloc(sizeof(SDL_Rect));
  env->settings = malloc(sizeof(SDL_Rect));
  for (uint i = 0; i < nb_cases; i++) {
    env->square_angle[i] = 0;
  }

  // textures
  env->background = IMG_LoadTexture(ren, BACKGROUND);
  if (!env->background)
    ERROR("IMG_LoadTexture: %s\n", BACKGROUND);

  env->corner = IMG_LoadTexture(ren, shape_CORNER);
  if (!env->corner)
    ERROR("IMG_LoadTexture: %s\n", shape_CORNER);

  env->tee = IMG_LoadTexture(ren, shape_TEE);
  if (!env->tee)
    ERROR("IMG_LoadTexture: %s\n", shape_TEE);

  env->segment = IMG_LoadTexture(ren, shape_SEGMENT);
  if (!env->segment)
    ERROR("IMG_LoadTexture: %s\n", shape_SEGMENT);

  env->endpoint = IMG_LoadTexture(ren, shape_ENDPOINT);
  if (!env->endpoint)
    ERROR("IMG_LoadTexture:m mo %s\n", shape_ENDPOINT);

  env->cross = IMG_LoadTexture(ren, shape_CROSS);
  if (!env->cross)
    ERROR("IMG_LoadTexture: %s\n", shape_CROSS);

  env->key_settings =
      (SDL_Keycode *)malloc(sizeof(SDL_Keycode) * NB_INTERACTIONS);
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

  env->texture_solve = IMG_LoadTexture(ren, IMG_SOLVE);
  if (!env->texture_menu)
    ERROR("IMG_LoadTexture: %s\n", IMG_SOLVE);

  env->texture_quit = IMG_LoadTexture(ren, IMG_QUIT);
  if (!env->texture_quit)
    ERROR("IMG_LoadTexture: %s\n", IMG_QUIT);

  env->texture_settings = IMG_LoadTexture(ren, IMG_SETTINGS);
  if (!env->texture_quit)
    ERROR("IMG_LoadTexture: %s\n", IMG_SETTINGS);
  return env;
}

/* **************************************************************** */

static void draw_highlight(SDL_Renderer *ren, SDL_Rect *rect, int thickness) {
  // Couleur
  int r = 255, g = 255, b = 0;

  for (int i = 0; i < thickness; i++) {
    int alpha = 255 - (i * 20);
    if (alpha < 0)
      alpha = 0;

    SDL_SetRenderDrawColor(ren, r, g, b, alpha);

    SDL_Rect outline = {rect->x - i, rect->y - i, rect->w + 2 * i,
                        rect->h + 2 * i};
    SDL_RenderDrawRect(ren, &outline);
  }

  SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
}

static void victory(SDL_Renderer *ren, const char *font_path, int win_width,
                    int win_height) {
  TTF_Font *font = TTF_OpenFont(font_path, 100);

  SDL_Color color = {0, 0, 0, 255};

  SDL_Surface *text_surface = TTF_RenderText_Blended(font, "VICTORY", color);
  SDL_Texture *text_texture = SDL_CreateTextureFromSurface(ren, text_surface);
  SDL_FreeSurface(text_surface);

  int text_w, text_h;
  SDL_QueryTexture(text_texture, NULL, NULL, &text_w, &text_h);

  SDL_Rect text_rect = {(win_width - text_w) / 2,
                        (win_height - text_h) / 3 - 200, text_w, text_h};

  SDL_RenderCopy(ren, text_texture, NULL, &text_rect);
  SDL_DestroyTexture(text_texture);
  TTF_CloseFont(font);
}

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  int win_width, win_height;
  SDL_GetWindowSize(win, &win_width, &win_height);

  int nb_cols = game_nb_cols(env->g);
  int nb_rows = game_nb_rows(env->g);
  int nb_cases = nb_cols * nb_rows;

  int w = win_width / nb_cols;
  int h = win_height / nb_rows;
  int img_size = 0.6 * MIN(w, h);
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
    env->square_angle[i] = game_get_piece_orientation(env->g, row, col) * 90.0;
    shape s = game_get_piece_shape(env->g, row, col);
    switch (s) {
    case TEE:
      SDL_RenderCopyEx(ren, env->tee, NULL, &env->square_rect[i],
                       env->square_angle[i], NULL, SDL_FLIP_NONE);
      break;
    case SEGMENT:
      SDL_RenderCopyEx(ren, env->segment, NULL, &env->square_rect[i],
                       env->square_angle[i], NULL, SDL_FLIP_NONE);
      break;
    case ENDPOINT:
      SDL_RenderCopyEx(ren, env->endpoint, NULL, &env->square_rect[i],
                       env->square_angle[i], NULL, SDL_FLIP_NONE);
      break;
    case CROSS:
      SDL_RenderCopyEx(ren, env->cross, NULL, &env->square_rect[i],
                       env->square_angle[i], NULL, SDL_FLIP_NONE);
      break;

    case CORNER:
      SDL_RenderCopyEx(ren, env->corner, NULL, &env->square_rect[i],
                       env->square_angle[i], NULL, SDL_FLIP_NONE);
      break;

    case EMPTY:
      break;

    default:
      break;
    }
  }

  int button_height = win_height / 12;
  int button_width = win_width / 5;

  int button_y = win_height - button_height - 10;

  env->undo->x = (win_width - 4 * button_width) / 2;
  env->undo->y = button_y;
  env->undo->w = button_width;
  env->undo->h = button_height;
  SDL_RenderCopy(ren, env->texture_undo, NULL, env->undo);

  env->redo->x = env->undo->x + button_width;
  env->redo->y = button_y;
  env->redo->w = button_width;
  env->redo->h = button_height;
  SDL_RenderCopy(ren, env->texture_redo, NULL, env->redo);

  env->shuffle->x = env->redo->x + button_width;
  env->shuffle->y = button_y;
  env->shuffle->w = button_width;
  env->shuffle->h = button_height;
  SDL_RenderCopy(ren, env->texture_shuffle, NULL, env->shuffle);

  env->solve->x = env->shuffle->x + button_width;
  env->solve->y = button_y;
  env->solve->w = button_width;
  env->solve->h = button_height;
  SDL_RenderCopy(ren, env->texture_solve, NULL, env->solve);

  int icon_size = win_height / 12;
  int margin = 10;

  env->menu->x = win_width - icon_size - margin;
  env->menu->y = margin;
  env->menu->w = icon_size;
  env->menu->h = icon_size;
  SDL_RenderCopy(ren, env->texture_menu, NULL, env->menu);

  env->settings->x = win_width - icon_size - margin;
  env->settings->y = margin + icon_size + margin;
  env->settings->w = icon_size;
  env->settings->h = icon_size;
  SDL_RenderCopy(ren, env->texture_settings, NULL, env->settings);

  env->quit->x = win_width - icon_size - margin;
  env->quit->y = margin + 2 * (icon_size + margin);
  env->quit->w = icon_size;
  env->quit->h = icon_size;
  SDL_RenderCopy(ren, env->texture_quit, NULL, env->quit);

  if (game_won(env->g)) {
    victory(ren, "res/egypt.ttf", win_width, win_height);
  }

  draw_highlight(ren, &env->square_rect[env->current_pos], 2);
}

/* **************************************************************** */

static void execute_move(Env *env, moves pressed_key) {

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
    }
    return;
  }

  switch (pressed_key) {
  case ROT_RIGHT:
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
    break;
  case REDO:
    game_redo(env->g);
    for (int i = 0; i < nb_cols; i++) {
      for (int j = 0; j < nb_rows; j++) {
        env->square_angle[i * nb_cols + j] =
            90.0 * game_get_piece_orientation(env->g, i, j);
      }
    }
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

static void detect_execute_action(Env *env, int x, int y) {
  int nb_cols = game_nb_cols(env->g);
  int nb_rows = game_nb_rows(env->g);
  int button_x = (x - env->undo->x) / (env->undo->w);
  switch (button_x) {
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
    game_solve(env->g);
    break;
  default:
    break;
  }
}

static void render_settings(SDL_Window *main_win) {
  int win_width, win_height;
  SDL_GetWindowSize(main_win, &win_width, &win_height);

  SDL_Window *settings_win = SDL_CreateWindow(
      "Settings", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, win_width,
      win_height, SDL_WINDOW_SHOWN);
  if (!settings_win) {
    printf("Erreur SDL_CreateWindow: %s\n", SDL_GetError());
    return;
  }

  SDL_Renderer *settings_ren =
      SDL_CreateRenderer(settings_win, -1, SDL_RENDERER_ACCELERATED);
  if (!settings_ren) {
    printf("Erreur SDL_CreateRenderer: %s\n", SDL_GetError());
    SDL_DestroyWindow(settings_win);
    return;
  }

  if (TTF_Init() == -1) {
    printf("Erreur TTF_Init: %s\n", TTF_GetError());
    SDL_DestroyRenderer(settings_ren);
    SDL_DestroyWindow(settings_win);
    return;
  }

  TTF_Font *font = TTF_OpenFont("res/Arimo-Regular.ttf", 24);
  if (!font) {
    printf("Erreur TTF_OpenFont: %s\n", TTF_GetError());
    TTF_Quit();
    SDL_DestroyRenderer(settings_ren);
    SDL_DestroyWindow(settings_win);
    return;
  }

  SDL_Texture *settingsBack = IMG_LoadTexture(settings_ren, SettingsBACKGROUND);
  if (!settingsBack)
    ERROR("IMG_LoadTexture: %s\n", SettingsBACKGROUND);
  SDL_Color white = {255, 255, 255, 255};

  char *settings_text[] = {
      "GAME SETTINGS",
      "\n",
      "Left Click  - Rotate piece left",
      "Right Click - Rotate piece right",
      "Arrow Keys  - Move selection",
      "A           - Rotate left (like Left Click)",
      "E           - Rotate right (like Right Click)",
      "U           - Undo last move",
      "R           - Redo last undone move",
      "S           - Shuffle pieces",
      "\n",
      "To create your own game, return to the main window and choose 'Menu'",
      "After you have 2 options:",
      " - Import your game by placing it in the game folder and typing its "
      "name in 'Import'",
      " - Enter 6 keys parameters",
      "\n",
      "If you have others questios about game, write a message to Orucoglu "
      "Bora: hamlet.karapetyan@etu.u-bordeaux.fr ",
      ""};

  int num_lines = 17;

  bool running = true;
  SDL_Event e;

  while (running) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT ||
          (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) ||
          (e.type == SDL_WINDOWEVENT &&
           e.window.event == SDL_WINDOWEVENT_CLOSE)) {
        running = false;
      }
    }

    SDL_SetRenderDrawColor(settings_ren, 0, 0, 0, 255);
    SDL_RenderClear(settings_ren);
    SDL_RenderCopy(settings_ren, settingsBack, NULL, NULL);

    int y_offset = 50;
    for (int i = 0; i < num_lines; i++) {
      SDL_Surface *text_surface =
          TTF_RenderText_Solid(font, settings_text[i], white);
      if (text_surface) {
        SDL_Texture *text_texture =
            SDL_CreateTextureFromSurface(settings_ren, text_surface);
        SDL_Rect text_rect = {50, y_offset, text_surface->w, text_surface->h};
        SDL_RenderCopy(settings_ren, text_texture, NULL, &text_rect);
        y_offset += text_surface->h + 10;
        SDL_FreeSurface(text_surface);
        SDL_DestroyTexture(text_texture);
      }
    }

    SDL_RenderPresent(settings_ren);
  }

  TTF_CloseFont(font);
  TTF_Quit();
  SDL_DestroyRenderer(settings_ren);
  SDL_DestroyWindow(settings_win);
}

static game render_menu(SDL_Window *main_win, Env *env) {
  game g;
  int win_width, win_height;
  SDL_GetWindowSize(main_win, &win_width, &win_height);
  win_width = win_width / 1.5;
  win_height = win_height / 1.5;
  SDL_Window *menu_win =
      SDL_CreateWindow("Menu", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                       win_width, win_height, SDL_WINDOW_SHOWN);

  if (!menu_win) {
    printf("Erreur SDL_CreateWindow: %s\n", SDL_GetError());
    return NULL;
  }

  SDL_Renderer *menu_ren =
      SDL_CreateRenderer(menu_win, -1, SDL_RENDERER_ACCELERATED);
  if (!menu_ren) {
    printf("Erreur SDL_CreateRenderer: %s\n", SDL_GetError());
    SDL_DestroyWindow(menu_win);
    return NULL;
  }

  if (TTF_Init() == -1) {
    printf("Erreur TTF_Init: %s\n", TTF_GetError());
    SDL_DestroyRenderer(menu_ren);
    SDL_DestroyWindow(menu_win);
    return NULL;
  }

  TTF_Font *font = TTF_OpenFont("res/Arimo-Regular.ttf", 24);
  if (!font) {
    font = TTF_OpenFont("res/Arimo-Regular.ttf", 24);
    if (!font) {
      printf("Erreur TTF_OpenFont: %s\n", TTF_GetError());
      TTF_Quit();
      SDL_DestroyRenderer(menu_ren);
      SDL_DestroyWindow(menu_win);
      return NULL;
    }
  }

  SDL_Texture *menuBack = IMG_LoadTexture(menu_ren, MenuBACKGROUND);
  if (!menuBack)
    ERROR("IMG_LoadTexture: %s\n", MenuBACKGROUND);

  int case_height = round((win_height - 20) / 15);
  int case_width = win_width - 50;
  SDL_Rect import = {20, 10, case_width, case_height};
  SDL_Rect options[6] = {
      {20, (3 * case_height) + 10, (case_width / 2) - 20, case_height},
      {(case_width / 2) + 10, (3 * case_height) + 10, (case_width / 2) - 20,
       case_height},
      {20, (4.5 * case_height) + 10, (case_width / 2) - 20, case_height},
      {(case_width / 2) + 10, (4.5 * case_height) + 10, (case_width / 2) - 20,
       case_height},
      {20, (6 * case_height) + 10, (case_width / 2) - 20, case_height},
      {(case_width / 2) + 10, (6 * case_height) + 10, (case_width / 2) - 20,
       case_height}};
  SDL_Rect save_load[NUM_SAVES] = {{(case_width / 6), (9 * case_height) + 10,
                                    (case_width / 3) - 20, case_height},
                                   {(case_width / 3), (9 * case_height) + 10,
                                    (case_width / 3) - 20, case_height},
                                   {2 * (case_width / 3),
                                    (9 * case_height) + 10,
                                    (case_width / 3) - 20, case_height}};

  SDL_Rect create = {20, 7.5 * case_height, case_width, case_height};
  SDL_Rect load = {20, (10.5 * case_height) + 10, (case_width / 2) - 20,
                   case_height};
  printf("load\n");
  SDL_Rect save = {(case_width / 2) + 10, (10.5 * case_height) + 10,
                   (case_width / 2) - 20, case_height};
  printf("save\n");
  // Process
  char inputImport[] = "Enter the file path of your saved game";
  char inputs[6][10] = {"", "", "", "", "", ""};
  bool running = true;
  bool isTouched[6] = {0, 0, 0, 0, 0, 0};
  bool copy[NUM_SAVES];
  for (int i; i < NUM_SAVES; i++) {
    copy[i] = false;
  }
  SDL_Event e;
  printf("running\n");
  while (running) {
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT ||
          (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) ||
          (e.type == SDL_WINDOWEVENT &&
           e.window.event == SDL_WINDOWEVENT_CLOSE)) {
        running = false;
        g = NULL;
      }
      printf("what\n");
      if (e.type == SDL_MOUSEBUTTONDOWN) {
        printf("event idk\n");
        int x = e.button.x, y = e.button.y;
        if (x >= import.x && x <= import.x + import.w && y >= import.y &&
            y <= import.y + import.h) {
          isTouched[0] = 1;
        } else if (x >= create.x && x <= create.x + create.w && y >= create.y &&
                   y <= create.y + create.h) {
          g = game_random(
              strtol(inputs[0], NULL, 10), strtol(inputs[1], NULL, 10),
              strtol(inputs[2], NULL, 10), strtol(inputs[3], NULL, 10),
              strtol(inputs[4], NULL, 10));
          if (strtol(inputs[5], NULL, 10) == 1)
            game_shuffle_orientation(g);
          running = false;
        } else {
          for (int i = 0; i < 6; i++) {
            if (x >= options[i].x && x <= options[i].x + options[i].w &&
                y >= options[i].y && y <= options[i].y + options[i].h) {
              memset(isTouched, 0, sizeof(isTouched));
              isTouched[i + 1] = 1;
            }
          }
          for (int i = 0; i < NUM_SAVES; i++) {
            printf("i\n");
            if (x >= save_load[i].x && x <= save_load[i].x + save_load[i].w &&
                y >= save_load[i].y && y <= save_load[i].y + save_load[i].h) {
              memset(copy, false, sizeof(*copy));
              copy[i] = true;
            }
          }
        }
        printf("right before load comparison");
        if (x >= load.x && x <= load.x + load.w && y >= load.y &&
            y <= load.y + load.h) {
          for (int i = 0; i < NUM_SAVES; i++) {
            if (copy[i]) {
              char *savenum = "  ";
              sprintf(savenum, "%d\n", i);
              char *filename = strcat(strcat("save", savenum), ".txt");
              printf("%s\n", filename);
              g = game_load(filename);
              running = false;
              break;
            }
          }
        } else if (x >= save.x && x <= save.x + save.w && y >= save.y &&
                   y <= save.y + save.h) {
          for (int i = 0; i < NUM_SAVES; i++) {
            if (copy[i]) {
              char *savenum = "  ";
              sprintf(savenum, "%d\n", i);
              game check = game_load(strcat(strcat("save", savenum), ".txt"));
              if (game_equal(env->g, check, false)) {
                printf("Game already saved");
              } else {
                game_save(env->g, strcat(strcat("save", savenum), ".txt"));
                draw_highlight(menu_ren, &save_load[i], 0.01);
                break;
              }
            }
          }
        }
      }
      printf("mouse events\n");

      if (isTouched[0]) {
        if (!strcmp(inputImport, "Enter the file path of your saved game")) {
          inputImport[0] = '\0';
        }
        if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_BACKSPACE &&
            strlen(inputImport) > 0) {
          inputImport[strlen(inputImport) - 1] = '\0';
        }
        if (e.type == SDL_TEXTINPUT) {
          if (strlen(inputImport) + strlen(e.text.text) < 100) {
            strcat(inputImport, e.text.text);
          }
        }
        if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_RETURN) {
          isTouched[0] = 0;
          g = game_load(inputImport);
          running = false;
        }
      }

      for (int i = 0; i < 6; i++) {
        if (isTouched[i + 1]) {
          if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_BACKSPACE &&
              strlen(inputs[i]) > 0) {
            inputs[i][strlen(inputs[i]) - 1] = '\0';
          }

          if (e.type == SDL_TEXTINPUT) {
            if (i == 2 || i == 5) {
              if (strlen(inputs[i]) < 1 && e.text.text[0] >= '0' &&
                  e.text.text[0] <= '1') {
                strcat(inputs[i], e.text.text);
              }
            } else {
              if (strlen(inputs[i]) < 10 && e.text.text[0] >= '0' &&
                  e.text.text[0] <= '9') {
                strcat(inputs[i], e.text.text);
              }
            }
          }
        }
      }
    }

    SDL_Color color = {0, 0, 0, 255};
    SDL_Color bg_color = {0, 0, 0, 255};
    SDL_Color active_color = {100, 100, 255, 255};

    SDL_SetRenderDrawColor(menu_ren, bg_color.r, bg_color.g, bg_color.b,
                           bg_color.a);
    SDL_RenderClear(menu_ren);
    SDL_RenderCopy(menu_ren, menuBack, NULL, NULL);

    SDL_SetRenderDrawColor(menu_ren, 0, 0, 0, 255);
    SDL_RenderDrawRect(menu_ren, &import);
    for (int i = 0; i < 6; i++) {
      if (isTouched[i + 1]) {
        SDL_SetRenderDrawColor(menu_ren, active_color.r, active_color.g,
                               active_color.b, active_color.a);
        SDL_RenderDrawRect(menu_ren, &options[i]);
        SDL_SetRenderDrawColor(menu_ren, 0, 0, 0, 255);
      } else {
        SDL_RenderDrawRect(menu_ren, &options[i]);
      }
    }
    SDL_RenderDrawRect(menu_ren, &create);
    SDL_RenderDrawRect(menu_ren, &load);
    SDL_RenderDrawRect(menu_ren, &save);
    for (int i = 0; i < NUM_SAVES; i++) {
      SDL_RenderDrawRect(menu_ren, &save_load[i]);
    }

    const char *placeholders[6] = {"Nb rows",  "Nb cols",  "Wrapping",
                                   "Nb empty", "Nb extra", "Shuffle"};

    SDL_Surface *importSurface = TTF_RenderText_Solid(font, inputImport, color);
    SDL_Texture *importTexture =
        SDL_CreateTextureFromSurface(menu_ren, importSurface);
    SDL_Rect importTextRect = import;
    importTextRect.x += 10;
    importTextRect.y -= 10;
    importTextRect.w -= 20;
    if (importSurface) {
      importTextRect.y += (import.h - importSurface->h) / 2;
      SDL_RenderCopy(menu_ren, importTexture, NULL, &importTextRect);
      SDL_FreeSurface(importSurface);
      SDL_DestroyTexture(importTexture);
    }

    for (int i = 0; i < 6; i++) {
      const char *text = strlen(inputs[i]) > 0 ? inputs[i] : placeholders[i];
      SDL_Surface *optionSurface = TTF_RenderText_Solid(font, text, color);
      SDL_Texture *optionTexture =
          SDL_CreateTextureFromSurface(menu_ren, optionSurface);

      SDL_Rect optionTextRect = options[i];
      optionTextRect.x += 10;
      optionTextRect.y -= 10;
      optionTextRect.w -= 20;

      if (optionSurface) {
        optionTextRect.y += (options[i].h - optionSurface->h) / 2;
        SDL_RenderCopy(menu_ren, optionTexture, NULL, &optionTextRect);

        if (isTouched[i + 1]) {
          int cursor_x =
              optionTextRect.x + (strlen(inputs[i]) > 0 ? optionSurface->w : 0);
          SDL_Rect cursor = {cursor_x, optionTextRect.y, 2, optionTextRect.h};
          SDL_SetRenderDrawColor(menu_ren, 0, 0, 0, 255);
          SDL_RenderFillRect(menu_ren, &cursor);
        }

        SDL_FreeSurface(optionSurface);
        SDL_DestroyTexture(optionTexture);
      }
    }

    SDL_Surface *CreateSurface =
        TTF_RenderText_Solid(font, "create your game", color);
    SDL_Texture *CreateTexture =
        SDL_CreateTextureFromSurface(menu_ren, CreateSurface);
    SDL_Rect CreateTextRect = create;
    CreateTextRect.x += 10;
    CreateTextRect.y -= 10;
    CreateTextRect.w -= 20;
    if (CreateSurface) {
      CreateTextRect.y += (create.h - CreateSurface->h) / 2;
      SDL_RenderCopy(menu_ren, CreateTexture, NULL, &CreateTextRect);
      SDL_FreeSurface(CreateSurface);
      SDL_DestroyTexture(CreateTexture);
    }

    SDL_Surface *LoadSurface =
        TTF_RenderText_Solid(font, "Load Selected", color);
    SDL_Texture *LoadTexture =
        SDL_CreateTextureFromSurface(menu_ren, LoadSurface);
    SDL_Rect LoadTextRect = load;
    LoadTextRect.x += 10;
    LoadTextRect.y -= 10;
    LoadTextRect.w -= 20;
    if (LoadSurface) {
      LoadTextRect.y += (load.h - LoadSurface->h) / 2;
      SDL_RenderCopy(menu_ren, LoadTexture, NULL, &LoadTextRect);
      SDL_FreeSurface(LoadSurface);
      SDL_DestroyTexture(LoadTexture);
    }

    SDL_Surface *SaveSurface =
        TTF_RenderText_Solid(font, "Save game into selected", color);
    SDL_Texture *SaveTexture =
        SDL_CreateTextureFromSurface(menu_ren, LoadSurface);
    SDL_Rect SaveTextRect = save;
    SaveTextRect.x += 10;
    SaveTextRect.y -= 10;
    SaveTextRect.w -= 20;
    if (SaveSurface) {
      SaveTextRect.y += (load.h - SaveSurface->h) / 2;
      SDL_RenderCopy(menu_ren, SaveTexture, NULL, &SaveTextRect);
      SDL_FreeSurface(SaveSurface);
      SDL_DestroyTexture(SaveTexture);
    }

    SDL_RenderPresent(menu_ren);
  }

  // Clean
  TTF_CloseFont(font);
  TTF_Quit();
  SDL_DestroyRenderer(menu_ren);
  SDL_DestroyWindow(menu_win);
  return g;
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

    if (mouse_x >= env->settings->x &&
        mouse_x <= env->settings->x + env->settings->w &&
        mouse_y >= env->settings->y &&
        mouse_y <= env->settings->y + env->settings->h) {
      render_settings(win);
    }
    if (mouse_x >= env->quit->x && mouse_x <= env->quit->x + env->quit->w &&
        mouse_y >= env->quit->y && mouse_y <= env->quit->y + env->quit->h) {
      return true;
    }
    if (mouse_x >= env->menu->x && mouse_x <= env->menu->x + env->menu->w &&
        mouse_y >= env->menu->y && mouse_y <= env->menu->y + env->menu->h) {
      game g = render_menu(win, env);
      if (g) {
        env->g = g;
        free(env->square_rect);
        free(env->square_angle);
        uint nb_cases = game_nb_cols(env->g) * game_nb_rows(env->g);

        env->square_rect = malloc(nb_cases * sizeof(SDL_Rect));
        env->square_angle = malloc(nb_cases * sizeof(double));
        for (uint i = 0; i < nb_cases; i++) {
          uint i_row = i / game_nb_cols(env->g);
          uint i_col = i % game_nb_cols(env->g);
          env->square_angle[i] =
              90.0 * game_get_piece_orientation(env->g, i_row, i_col);
        }
      } else {
        printf("Sorry, your game is invalid, try again\n");
      }
    }

    SDL_Rect buttons_area;
    buttons_area.x = env->undo->x;
    buttons_area.y = env->undo->y;
    buttons_area.w = env->solve->x + env->solve->w;
    buttons_area.h = env->solve->y + env->solve->h;
    if (mouse_x >= buttons_area.x && mouse_x <= buttons_area.w &&
        mouse_y >= buttons_area.y && mouse_y <= buttons_area.h) {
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
  SDL_DestroyTexture(env->background);
  SDL_DestroyTexture(env->segment);
  SDL_DestroyTexture(env->corner);
  SDL_DestroyTexture(env->cross);
  SDL_DestroyTexture(env->endpoint);
  SDL_DestroyTexture(env->tee);
  SDL_DestroyTexture(env->texture_menu);
  SDL_DestroyTexture(env->texture_shuffle);
  SDL_DestroyTexture(env->texture_solve);
  SDL_DestroyTexture(env->texture_undo);
  SDL_DestroyTexture(env->texture_redo);
  SDL_DestroyTexture(env->texture_quit);
  SDL_DestroyTexture(env->texture_settings);
  free(env);
}

/* **************************************************************** */

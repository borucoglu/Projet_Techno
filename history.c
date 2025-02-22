#include "history.h"
#include "stack.h"

typedef struct history {
  // structure composed of 2 stacks to handle the history
  stack *past;  // past used for game undo
  stack *futur; // future used for game redo
} history;

history *create_history(void) {
  // creates a structure of type history
  history *h = malloc(sizeof(history));
  h->past = create_empty_stack();
  h->futur = create_empty_stack();
  return h;
}

void free_history(history *h) {
  // free a structure of type history
  if (h == NULL) {
    return;
  }
  free_stack(h->past);
  free_stack(h->futur);
  free(h);
}

void add_entry_history(turn t, history *h) {
  // adds an entry for past and empties future
  if (h->futur != NULL)
    free_stack(h->futur);
  h->futur = create_empty_stack();
  push(h->past, t);
}

int sizenext_history(history *h) { return h->futur->size; }

int sizeprev_history(history *h) { return h->past->size; }

void rewind_history(history *h) {
  // goes back in history by one, adds undone move to future
  if (sizeprev_history(h) <= 0) {
    return;
  }
  turn last_t = pull(h->past);
  push(h->futur, last_t);
}

void continue_history(history *h) {
  // opposite of rewind, redoes move and moves the top entry in future to past
  if (sizenext_history(h) <= 0) {
    return;
  }
  turn next_t = pull(h->futur);
  push(h->past, next_t);
}

turn *last_move_history(history *h) {
  // returns top move in past
  if (sizeprev_history(h) <= 0) {
    return NULL;
  }
  return &(h->past->data[h->past->size - 1]);
}

turn *next_move_history(history *h) {
  // returns top move in future
  if (sizenext_history(h) <= 0) {
    return NULL;
  }
  return &(h->futur->data[h->futur->size - 1]);
}

history *reset_history(history *h) {
  // reset history
  if (!h) {
    free_history(h);
    return create_history();
  }
  return h;
}

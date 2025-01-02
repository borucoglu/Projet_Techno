#include "history.h"
#include "stack.h"

typedef struct history {
  stack *past;
  stack *futur;
} history;

history *create_history(void) {
  history *h = malloc(sizeof(history));
  h->past = create_empty_stack();
  h->futur = create_empty_stack();
  return h;
}

void free_history(history *h) {
  if (h == NULL) {
    return;
  }
  free_stack(h->past);
  free_stack(h->futur);
  free(h);
}

void add_entry_history(turn t, history *h) {
  if (h->futur != NULL)
    free_stack(h->futur);
  h->futur = create_empty_stack();
  push(h->past, t);
}

int sizenext_history(history *h) { return h->futur->size; }

int sizeprev_history(history *h) { return h->past->size; }

void rewind_history(history *h) {
  if (sizeprev_history(h) <= 0) {
    return;
  }
  turn last_t = pull(h->past);
  push(h->futur, last_t);
}

void continue_history(history *h) {
  if (sizenext_history(h) <= 0) {
    return;
  }
  turn next_t = pull(h->futur);
  push(h->past, next_t);
}

turn *last_move_history(history *h) {
  if (sizeprev_history(h) <= 0) {
    return NULL;
  }
  return &(h->past->data[h->past->size - 1]);
}

turn *next_move_history(history *h) {
  if (sizenext_history(h) <= 0) {
    return NULL;
  }
  return &(h->futur->data[h->futur->size - 1]);
}

history *copy_history(history *h) {
  if (sizenext_history(h) <= 0) {
    return NULL;
  }
  history *copied_h = create_history();
  copy_stack(h->past, copied_h->past);
  copy_stack(h->futur, copied_h->futur);
  return copied_h;
}

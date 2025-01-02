/*
                    <>
        .-"""-.       ||::::::==========
       /= ___  \      ||::::::==========
      |- /~~~\  |     ||::::::==========
      |=( '.' ) |     ||================
      \__\_=_/__/     ||================
       {_______}      ||================
     /` *       `'--._||
    /= .     [] .     { >
   /  /|ooo     |`'--'||
  (   )\_______/      ||
   \``\/       \      ||
    `-| ==    \_|     ||
      /         |     ||
     |=   >\  __/     ||
     \   \ |- --|     ||
      \ __| \___/     ||
      _{__} _{__}     ||
     (    )(    )     ||
 ^^~  `"""  `"""  ~^^^~^^~~~^^^~^^^~^^^~^^~^

*/
#include "history.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct stack_s {
  turn *data;
  int capacity;
  int size;
} stack;

void double_stack(stack *s);

void shrink_stack(stack *s);

/*crer une pile vide*/
stack *create_empty_stack(void);

void free_stack(stack *s);

/*retourne true si la pile est vide false si non*/
bool is_empty_stack(stack *);

/*ajoute un elment a la pile renvoie 1 si l'ajout c'est bien effectuer 0 si
 * non*/
void push(stack *, turn);

/*retire un elment de la pile et le renvoie*/
turn pull(stack *);

/*copie les elements de la premiere pile dans deuxieme*/
void copy_stack(stack *, stack *);

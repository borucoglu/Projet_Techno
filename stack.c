#include "stack.h"

void double_stack(stack *s){
    int new_capacity = s->capacity * 2;
    s->data = realloc(s->data, new_capacity * sizeof(struct turn_s));
    s->capacity = new_capacity;
}

void shrink_stack(stack *s){
    int new_capacity = s->capacity / 2;
    s->data = realloc(s->data, new_capacity * sizeof(struct turn_s));
    s->capacity = new_capacity;
}

stack *create_empty_stack(void){
    stack *s = malloc(sizeof(struct stack_s));
    s->capacity = 1;
    s->size = 0;
    s->data = malloc(s->capacity*sizeof(struct turn_s));
    return s;
}


void free_stack(stack *s){
    if (s == NULL){
        return;
    }
    free(s->data);
    free(s);
}

bool is_empty_stack(stack *s){
    return s->size == 0;
}


void push(stack *s, turn t){
    if (s->size == s->capacity){
        double_stack(s);
    }  
    s->data[s->size] = t;
    s->size ++;
}

turn pull(stack *s){
    if (is_empty_stack(s)){
        printf("Stack is empty\n");
        exit(EXIT_FAILURE);
    }
    if (s->size < s->capacity / 4){
        shrink_stack(s);
    }
    s->size --;
    return s->data[s->size];
}


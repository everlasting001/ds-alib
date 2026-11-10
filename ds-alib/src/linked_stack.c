#include "../include/linked_stack.h"
#include <stdlib.h>
#include <string.h>

// init 
int ls_init(linked_stack *s, size_t elem_size) {
    if (!s || elem_size == 0) return 0;
    
    s->top = NULL;
    s->size = 0;
    s->elem_size = elem_size;

    return 1;
}

// free
void ls_free(linked_stack *s) {
    if (!s) return;

    ls_node_t *p = s->top;
    while(p) {
        ls_node_t *next = p->next;
        free(p->data);
        free(p);
        p = next;
    }

    s->top = NULL;
    s->size = 0;
}

// Push
int ls_push(linked_stack *s, const void *elem) {
    if(!s || !elem) return 0;

    ls_node_t *n = (ls_node_t *)malloc(sizeof(ls_node_t));
    if(!n) return 0;

    n->data = malloc(s->elem_size);
    if(!n->data) {
        free(n);
        return 0;
    }

    memcpy(n->data, elem, s->elem_size);

    n->next = s->top;
    s->top = n;
    
    s->size++;
    return 1;
}

// Pop
int ls_pop(linked_stack *s, void *out) {
    if(!s || !s->top) return 0;
    
    ls_node_t *target = s->top;
    if(out) {
        memcpy(out, target->data, s->elem_size);
    }
    
    s->top = target->next;

    free(target->data);
    free(target);

    s->size--;
    return 1;
}

// Top
int ls_top(const linked_stack *s, void *out) {
    if(!s || !s->top || !out) return 0;

    memcpy(out, s->top->data, s->elem_size);
    
    return 1;
}

// isEmpty
int ls_empty(const linked_stack *s) {
    return !s || s->top == NULL;
}

// Len
int ls_size(const linked_stack *s) {
    return s ? s->size : 0;
}

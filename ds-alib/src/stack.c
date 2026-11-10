#include "../include/stack.h"

// init
int stack_init(stack_t *s, size_t elem_size) {
    if(!s) return 0;
    return al_init(&s->list, elem_size, 4); // 初始容量
}

// free
void stack_free(stack_t *s) {
    if(s) {
        al_free(&s->list);
    }
}

// push
int stack_push(stack_t *s, const void *elem) {
    if (!s) return 0;
    return al_push(&s->list, elem);
}

// pop
int stack_pop(stack_t *s, void *out) {
    if(!s) return 0;
    return al_pop(&s->list, out);
}

// 获取栈顶
int stack_top(const stack_t *s, void *out){
    if (!s) return 0;
    return al_get(&s->list, s->list.last - 1, out); // index = list->last - 1
}

// isEmpty
int stack_empty(const stack_t *s) {
    return !s || al_empty(&s->list);
}

// Len
int stack_size(const stack_t *s) {
    return s ? al_size(&s->list) : 0;
}
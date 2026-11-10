#ifndef LINKED_STACK_H
#define LINKED_STACK_H

#include <stddef.h>

/* 栈节点 */
typedef struct ls_node{
    struct ls_node *next;
    void *data;
} ls_node_t;

/* 链式栈管理结构 */
typedef struct {
    ls_node_t *top;
    int size;
    size_t elem_size;
} linked_stack;

int ls_init(linked_stack *s, size_t elem_size);
void ls_free(linked_stack *s);

int ls_push(linked_stack *s, const void *elem); // 入栈
int ls_pop(linked_stack *s, void *out);         // 出栈
int ls_top(const linked_stack *s, void *out);   // 获取栈顶
int ls_empty(const linked_stack *s);
int ls_size(const linked_stack *s);

#endif
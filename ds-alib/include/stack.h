#ifndef STACK_H
#define STACK_H

// 顺序栈 基于array_list实现 遵循LIFO
#include <stddef.h>
#include "../include/array_list.h"

typedef struct {
    array_list list;
} stack_t;

/* 初始化栈，指定元素大小 */
int stack_init(stack_t *s, size_t elem_size);

/* 释放栈内存 */
void stack_free(stack_t *s);

/* 入栈 */
int stack_push(stack_t *s, const void *elem);

/* 出栈（如果 out 不为空，则把出栈的元素拷贝到 out 里） */
int stack_pop(stack_t *s, void *out);

/* 获取栈顶元素（不删除） */
int stack_top(const stack_t *s, void *out);

/* 判断栈是否为空 */
int stack_empty(const stack_t *s);

/* 获取栈中元素个数 */
int stack_size(const stack_t *s);

#endif
// tests/test_linked_stack.c
#include <stdio.h>
#include <assert.h>
#include "../include/linked_stack.h"

void test_linked_stack() {
    linked_stack s;
    ls_init(&s, sizeof(int));

    // 1. 入栈测试
    int a = 1, b = 2, c = 3;
    ls_push(&s, &a);
    ls_push(&s, &b);
    ls_push(&s, &c);
    assert(ls_size(&s) == 3);

    // 栈顶应该是 c (3)
    int top_val;
    assert(ls_top(&s, &top_val) == 1 && top_val == 3);

    // 2. 出栈测试 (LIFO)
    int pop_val;
    assert(ls_pop(&s, &pop_val) == 1 && pop_val == 3);
    assert(ls_pop(&s, &pop_val) == 1 && pop_val == 2);
    assert(ls_size(&s) == 1);

    // 3. 清空并释放
    ls_free(&s);
    printf("[PASS] Linked Stack basic tests passed.\n");
}

int main() {
    test_linked_stack();
    return 0;
}
#include <stdio.h>
#include <assert.h>
#include "../include/stack.h"

void test_stack() {
    stack_t s;
    // 初始化栈，存 int 类型（底层初始容量会分配 4 个）
    assert(stack_init(&s, sizeof(int)) == 1);
    assert(stack_empty(&s) == 1);

    // 1. 入栈测试 (Push)
    int a = 1, b = 2, c = 3;
    stack_push(&s, &a);
    stack_push(&s, &b);
    stack_push(&s, &c);
    assert(stack_size(&s) == 3);

    // 2. 查看栈顶测试 (Top)
    int top_val;
    // 栈顶应该是最后进去的 c (3)
    assert(stack_top(&s, &top_val) == 1 && top_val == 3);
    assert(stack_size(&s) == 3); // 查看栈顶不会改变元素个数

    // 3. 出栈测试 (Pop - LIFO 后进先出)
    int pop_val;
    assert(stack_pop(&s, &pop_val) == 1 && pop_val == 3);
    assert(stack_pop(&s, &pop_val) == 1 && pop_val == 2);
    assert(stack_size(&s) == 1);

    // 4. 栈下溢防御测试 (空栈时出栈/取栈顶)
    // 此时栈里还有一个元素 (1)
    stack_pop(&s, &pop_val); 
    assert(stack_empty(&s) == 1); // 现在已经空了

    // 尝试对空栈进行 pop 和 top，必须返回 0 (失败)，且不能崩溃
    assert(stack_pop(&s, &pop_val) == 0);
    assert(stack_top(&s, &top_val) == 0);

    // 5. 压力测试：连续入栈触发底层 array_list 扩容
    // 因为底层初始容量是 4，我们塞 100 个进去，必定会触发多次 realloc
    int push_val;
    for (int i = 0; i < 100; i++) {
        push_val = i * 10;
        assert(stack_push(&s, &push_val) == 1);
    }
    assert(stack_size(&s) == 100);
    
    // 检查一下栈顶，应该是最后塞进去的 990
    assert(stack_top(&s, &top_val) == 1 && top_val == 990);

    // 6. 清空并释放
    stack_free(&s);
    printf("[PASS] Sequential Stack all tests passed.\n");
}

int main() {
    test_stack();
    return 0;
}
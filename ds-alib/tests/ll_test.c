#include <stdio.h>
#include <assert.h>
#include "../include/linked_list.h"

void test_linked_list() {
    linked_list list;
    
    // 1. 初始化与空表
    assert(ll_init(&list, sizeof(int)) == 1);
    assert(ll_empty(&list) == 1);

    // 2. 尾部插入 (测试 tail 指针)
    int val = 10;
    for (int i = 0; i < 5; i++) {
        assert(ll_push(&list, &val) == 1);
        val++;
    }
    assert(ll_size(&list) == 5);

    // 3. 头部插入 (测试空表与非空表的 tail 维护)
    int front = 99;
    assert(ll_push_front(&list, &front) == 1);
    int out;
    ll_get(&list, 0, &out);
    assert(out == 99);

    // 4. 查找与越界防御
    assert(ll_get(&list, 1, &out) == 1 && out == 10);
    assert(ll_get(&list, 100, &out) == 0); // 越界

    // 5. 中间插入
    int mid = 55;
    assert(ll_insert(&list, 2, &mid) == 1); // 99, 10, 55, 11...
    ll_get(&list, 2, &out);
    assert(out == 55);

    // 6. 删除节点 (测试删头和删尾)
    assert(ll_remove(&list, 0, &out) == 1 && out == 99); // 删头
    assert(ll_remove(&list, ll_size(&list) - 1, &out) == 1); // 删尾
    assert(ll_size(&list) == 5);

    ll_free(&list);
    printf("[PASS] Singly Linked List tests passed.\n");
}

int main() {
    test_linked_list();
    return 0;
}
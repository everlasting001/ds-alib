#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../include/linked_queue.h"

static void test_linked_queue(void) {
    linked_queue q;
    int out;

    // 1. 初始化和空队列
    assert(lq_init(&q, sizeof(int)) == 1);
    assert(lq_empty(&q) == 1);
    assert(lq_size(&q) == 0);
    assert(q.front == NULL && q.rear == NULL);
    assert(lq_pop(&q, &out) == 0);
    assert(lq_front(&q, &out) == 0);

    // 2. 入队，检查元素是拷贝存储，查看队头不改变长度
    int value = 10;
    assert(lq_push(&q, &value) == 1);
    assert(q.front == q.rear);
    value = 20;
    assert(lq_push(&q, &value) == 1);
    value = 30;
    assert(lq_push(&q, &value) == 1);
    value = 99;
    assert(lq_empty(&q) == 0);
    assert(lq_front(&q, &out) == 1 && out == 10);
    assert(lq_size(&q) == 3);
    assert(q.rear->next == NULL);

    // 3. 交错入队、出队，验证 FIFO
    assert(lq_pop(&q, &out) == 1 && out == 10);
    value = 40;
    assert(lq_push(&q, &value) == 1);
    assert(lq_size(&q) == 3);
    assert(lq_pop(&q, &out) == 1 && out == 20);
    assert(lq_pop(&q, &out) == 1 && out == 30);
    assert(q.front == q.rear);
    assert(lq_pop(&q, &out) == 1 && out == 40);
    assert(lq_empty(&q) == 1);
    assert(lq_size(&q) == 0);
    assert(q.front == NULL && q.rear == NULL);

    // 4. 最后一个节点出队后可再次入队，允许丢弃出队数据
    value = 50;
    assert(lq_push(&q, &value) == 1);
    assert(lq_front(&q, &out) == 1 && out == 50);
    assert(lq_pop(&q, NULL) == 1);
    assert(q.front == NULL && q.rear == NULL);
    assert(lq_size(&q) == 0);
    assert(lq_pop(&q, NULL) == 0);

    // 5. 释放非空队列，并检查状态重置及重复释放
    for(int i = 0; i < 100; i++) {
        assert(lq_push(&q, &i) == 1);
    }
    assert(lq_size(&q) == 100);
    lq_free(&q);
    assert(q.front == NULL && q.rear == NULL);
    assert(q.size == 0 && q.elem_size == 0);
    assert(lq_empty(&q) == 1);
    assert(lq_push(&q, &value) == 0);
    assert(lq_pop(&q, &out) == 0);
    assert(lq_front(&q, &out) == 0);
    lq_free(&q);

    // 6. 释放后重新初始化
    assert(lq_init(&q, sizeof(int)) == 1);
    assert(lq_push(&q, &value) == 1);
    assert(lq_pop(&q, &out) == 1 && out == value);
    lq_free(&q);
    puts("[PASS] Linked Queue basic and lifecycle tests passed.");
}

static void test_invalid_arguments(void) {
    linked_queue q;
    int value = 1;

    assert(lq_init(NULL, sizeof(int)) == 0);
    assert(lq_init(&q, 0) == 0);
    assert(lq_push(NULL, &value) == 0);
    assert(lq_pop(NULL, &value) == 0);
    assert(lq_front(NULL, &value) == 0);
    assert(lq_empty(NULL) == 1);
    assert(lq_size(NULL) == 0);
    lq_free(NULL);

    assert(lq_init(&q, sizeof(int)) == 1);
    assert(lq_push(&q, NULL) == 0);
    assert(lq_size(&q) == 0);
    assert(lq_push(&q, &value) == 1);
    assert(lq_front(&q, NULL) == 0);
    assert(lq_size(&q) == 1);
    lq_free(&q);
    puts("[PASS] Linked Queue invalid argument tests passed.");
}

static void test_struct_elements(void) {
    typedef struct {
        int id;
        char name[16];
    } item_t;

    linked_queue q;
    item_t item = {7, "queue"};
    item_t out;

    assert(lq_init(&q, sizeof(item_t)) == 1);
    assert(lq_push(&q, &item) == 1);
    item.id = 99;
    item.name[0] = 'X';
    assert(lq_pop(&q, &out) == 1);
    assert(out.id == 7);
    assert(strcmp(out.name, "queue") == 0);
    lq_free(&q);
    puts("[PASS] Linked Queue struct element tests passed.");
}

int main(void) {
    test_linked_queue();
    test_invalid_arguments();
    test_struct_elements();
    return 0;
}

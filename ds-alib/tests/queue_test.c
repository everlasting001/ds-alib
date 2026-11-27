#include <assert.h>
#include <stdio.h>
#include "../include/queue.h"

static void test_queue_wrap_and_grow(void) {
    queue_t q;
    int out;

    assert(queue_init(&q, sizeof(int)) == 1);
    assert(queue_empty(&q) == 1);
    assert(queue_size(&q) == 0);

    // 入队 10、20、30，填满初始容量为 4 的队列
    for(int value = 10; value <= 30; value += 10) {
        assert(queue_push(&q, &value) == 1);
    }
    assert(queue_size(&q) == 3);

    // 出队 10、20，剩下 30
    assert(queue_pop(&q, &out) == 1 && out == 10);
    assert(queue_pop(&q, &out) == 1 && out == 20);

    // 入队 40、50，使 rear 回绕，队列再次满
    for(int value = 40; value <= 50; value += 10) {
        assert(queue_push(&q, &value) == 1);
    }
    assert(q.capacity == 4);
    assert(q.front == 2);
    assert(q.rear == 1);

    // 入队 60，触发扩容
    int value = 60;
    assert(queue_push(&q, &value) == 1);

    assert(q.capacity == 8);
    assert(q.front == 0);
    assert(q.rear == 4);
    assert(queue_size(&q) == 4);

    // 查看队头，不应改变长度
    assert(queue_front(&q, &out) == 1 && out == 30);
    assert(queue_size(&q) == 4);

    // 验证扩容后仍然遵守 FIFO
    for(int expected = 30; expected <= 60; expected += 10) {
        assert(queue_pop(&q, &out) == 1);
        assert(out == expected);
    }

    assert(queue_empty(&q) == 1);
    assert(queue_size(&q) == 0);

    // 空队列不能出队或读取队头
    assert(queue_pop(&q, &out) == 0);
    assert(queue_front(&q, &out) == 0);

    queue_free(&q);
    puts("[PASS] Queue wrap and grow");
}

int main(void) {
    test_queue_wrap_and_grow();
    return 0;
}
#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>

/*    front                          rear  */
/*      ↓                              ↓    */
/*    +----+----+----+----+----+          */
/*    | 10 | 20 | 30 |    |    |  ← queue   */
/*    +----+----+----+----+----+          */
/*      ↑                              ↑    */
/*   pop (dequeue)             push (enqueue) */

/*
    关于这里使用front和count的说明：
        front count rear 知二求一
        顺序存储，可以直接计算出rear的位置
        同时巧妙地使用(queue->front + i) % queue->capacity解决回绕
*/

typedef struct {
    void *data;
    int front;
    int rear;
    int capacity;
    size_t elem_size;
} queue_t;

/*
    入队：rear向前追赶front
    出队：front向前追赶rear

    预留一个位置用于区分空队和满队

    空队列:rear == front
    满队列:front == (rear + 1) % capacity
*/

/* 初始化队列，指定元素大小 */
int queue_init(queue_t *q, size_t elem_size);

/* 释放队列内存 */
void queue_free(queue_t *q);

/* 入队（队尾） */
int queue_push(queue_t *q, const void *elem);

/* 出队（队头，如果 out 不为空，则把出队元素拷贝到 out 里） */
int queue_pop(queue_t *q, void *out);

/* 获取队头元素（不删除） */
int queue_front(const queue_t *q, void *out);

/* 判断队列是否为空 */
int queue_empty(const queue_t *q);

/* 获取队列中元素个数 */
int queue_size(const queue_t *q);

#endif
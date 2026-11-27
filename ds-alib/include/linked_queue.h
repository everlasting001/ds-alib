#ifndef LINKED_QUEUE_H
#define LINKED_QUEUE_H

#include <stddef.h>

/* 队列节点 */
typedef struct lq_node {
    struct lq_node *next;
    void *data;
} lq_node_t;

/* 链式队列管理结构：不带哨兵节点，尾节点的 next 为 NULL */
typedef struct {
    lq_node_t *front; // 第一个有效节点，空队列时为 NULL
    lq_node_t *rear;  // 最后一个有效节点，空队列时为 NULL
    int size;
    size_t elem_size;
} linked_queue;

/* 初始化，elem_size 必须大于 0。成功返回 1，失败返回 0。
 * 已初始化的队列应先释放，再重新初始化。 */
int lq_init(linked_queue *q, size_t elem_size);

/* 释放所有节点及其数据内存，重置所有字段；允许 q 为 NULL。
 * q 必须已成功初始化或整体置零。 */
void lq_free(linked_queue *q);

/* 队尾入队，拷贝 elem_size 字节。成功返回 1，失败返回 0。
 * 元素按字节浅拷贝，元素内部指针指向的资源由调用者管理。 */
int lq_push(linked_queue *q, const void *elem);

/* 队头出队，out 非空时拷贝出队元素；允许 out 为 NULL。
 * 成功返回 1，队空或参数无效时返回 0。 */
int lq_pop(linked_queue *q, void *out);

/* 查看队头，不删除；out 不可为 NULL。
 * 成功返回 1，队空或参数无效时返回 0。 */
int lq_front(const linked_queue *q, void *out);

/* 判断是否为空，NULL 视为空队列 */
int lq_empty(const linked_queue *q);

/* 返回元素个数，NULL 返回 0 */
int lq_size(const linked_queue *q);

#endif

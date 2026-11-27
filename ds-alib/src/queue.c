#include "../include/queue.h"
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * static
 * ========================================================================== */

// 第 index 个槽位的地址
static void *q_slot(const queue_t *q, int index) {
    return (char *)q->data + (size_t)index * q->elem_size;
}

// 扩容：把环形数据重排成从下标 1 开始的连续序列 (front 指向的是空槽位)
static int q_grow(queue_t *q) {
    int new_cap = q->capacity * 2;

    void *new_data = malloc(q->elem_size * (size_t)new_cap);
    if(!new_data) return 0;

    int count = (q->rear - q->front + q->capacity) % q->capacity;

    for (int i = 0; i < count; i++) {
        int src = (q->front + i + 1) % q->capacity;
        int dst = i + 1;
        memcpy((char *)new_data + (size_t)dst * q->elem_size, q_slot(q, src), q->elem_size);
    }

    free(q->data);
    q->data = new_data;
    q->capacity = new_cap;
    q->front = 0; // 队头前的空槽位，真正的队头在下标 1
    q->rear = count;
    return 1;
}   // 这个操作很贵 O(n)

/* ============================================================================
 * api
 * ========================================================================== */

// init
 int queue_init(queue_t *q, size_t elem_size) {
    if(!q || elem_size == 0) return 0;

    int init_cap = 4;
    q->data = malloc(elem_size * (size_t)init_cap);
    if(!q->data) return 0;

    q->front = 0;
    q->rear = 0;
    q->capacity = init_cap;
    q->elem_size = elem_size;
    return 1;
}

// free
void queue_free(queue_t *q) {
    if(!q) return;

    free(q->data);
    q->data = NULL;

    q->capacity = 0;
    q->front = 0;
    q->rear = 0;
    q->elem_size = 0;
}

// push
int queue_push(queue_t *q, const void *elem) {
    if(!q || !elem || q->capacity < 2) return 0;

    int next = (q->rear + 1) % q->capacity;
    if(next == q->front && !q_grow(q)) return 0;

    q->rear = (q->rear + 1) % q->capacity;

    memcpy(q_slot(q, q->rear), elem, q->elem_size);
    
    return 1;
}

// pop
int queue_pop(queue_t *q, void *out) {
    if(!q || q->rear == q->front) return 0;

    q->front = (q->front + 1) % q->capacity;

    if(out) memcpy(out, q_slot(q, q->front), q->elem_size);
    
    return 1;
}

// Get_Front_Data
int queue_front(const queue_t *q, void *out) {
    if(!q || !out || q->rear == q->front) return 0;

    int next = (q->front + 1) % q->capacity;
    memcpy(out, q_slot(q, next), q->elem_size);
    return 1;
}

// isEmpty
int queue_empty(const queue_t *q) {
    return !q || (q->front == q->rear);
}

// Len
int queue_size(const queue_t *q) {
    if(!q || q->capacity == 0) return 0;
    
    return ((q->rear + q->capacity - q->front) % q->capacity);
}
#include "../include/linked_queue.h"
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * static
 * ========================================================================== */

// 创建节点
static lq_node_t *create_node(const linked_queue *q, const void *elem){
    lq_node_t *new_node = (lq_node_t *)malloc(sizeof(lq_node_t));
    if(!new_node) return NULL;

    new_node->data = malloc(q->elem_size);
    if(!new_node->data){
        free(new_node);
        return NULL;
    }

    memcpy(new_node->data, elem, q->elem_size);
    new_node->next = NULL;
    return new_node;
}

/* ============================================================================
 * api
 * ========================================================================== */

// init
int lq_init(linked_queue *q, size_t elem_size){
    if (!q || elem_size == 0) return 0;
    
    q->elem_size = elem_size;
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
    
    return 1;
}

// free
void lq_free(linked_queue *q) {
    if(!q) return;

    while(q->front) {
        lq_node_t *next = q->front->next;
        free(q->front->data);
        free(q->front);
        q->front = next;
    }

    q->front = NULL;
    q->rear = NULL;
    q->elem_size = 0;
    q->size = 0;
}

// push
int lq_push(linked_queue *q, const void *elem){
    if(!q || !elem || q->elem_size == 0) return 0;

    lq_node_t *new_node = create_node(q, elem);
    if(!new_node) return 0;

    if(q->size == 0){
        q->front = new_node;
        q->rear = new_node;
    } else {
        q->rear->next = new_node;
        q->rear = q->rear->next;
    }
    q->size++;

    return 1;
}

// pop
int lq_pop(linked_queue *q, void *out) {
    if(!q || q->elem_size == 0 || !q->front) return 0;

    lq_node_t *prev_front = q->front;

    if(out) memcpy(out, prev_front->data, q->elem_size);

    q->front = q->front->next;
    if(q->front == NULL) q->rear = NULL;
    
    free(prev_front->data);
    free(prev_front);
    q->size--;

    return 1;
}

// lq_front
int lq_front(const linked_queue *q, void *out){
    if(!q || q->elem_size == 0 || !q->front || !out) return 0;
    
    memcpy(out, q->front->data, q->elem_size);

    return 1;
}

// isEmpty
int lq_empty(const linked_queue *q) {
    return !q || (q->size == 0);
}

// Len
int lq_size(const linked_queue *q) {
    if(!q) return 0;
    
    return q->size;
}

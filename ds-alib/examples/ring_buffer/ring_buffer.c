#include "ring_buffer.h"
#include <stdlib.h>
#include <string.h>

int rb_init(ring_buffer *rb, unsigned char *storage, int capacity){
    if(!rb || (capacity < 2) || !storage) return 0;

    rb->capacity = capacity;
    rb->data = storage;
    rb->front = 0;
    rb->rear = 0;

    return 1;
}

int rb_write(ring_buffer *rb, unsigned char byte){
    
    return 1;
}

// NULL 视为空
int rb_empty(const ring_buffer *rb){
    return !rb || (rb->front == rb->rear);
}

int rb_full(const ring_buffer *rb){
    if (!rb || !rb->data || rb->capacity < 2) return 0;

    return rb->front == (rb->rear + 1) % rb->capacity;
}

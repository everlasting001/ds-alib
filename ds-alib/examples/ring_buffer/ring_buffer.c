#include "ring_buffer.h"

int rb_init(ring_buffer *rb, unsigned char *storage, int capacity){
    if(!rb || (capacity < 2) || !storage) return 0;

    rb->capacity = capacity;
    rb->data = storage;
    rb->front = 0;
    rb->rear = 0;

    return 1;
}

int rb_write(ring_buffer *rb, unsigned char byte){
    if (!rb || !rb->data || rb->capacity < 2) return 0;

    int next = (rb->rear + 1) % rb->capacity;
    if(next == rb->front) return 0;
    
    rb->data[next] = byte;
    rb->rear = next;
    
    return 1;
}
int rb_read(ring_buffer *rb, unsigned char *out){
    if (!rb || !rb->data || rb->capacity < 2) return 0;
    if(rb_empty(rb)) return 0;

    int next = (rb->front + 1) % rb->capacity;
    if(out) *out = rb->data[next];
    rb->front = next;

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

int rb_size(const ring_buffer *rb){
    if(!rb || !rb->data || rb->capacity < 2) return 0;

    return (rb->rear + rb->capacity - rb->front) % rb->capacity;
}


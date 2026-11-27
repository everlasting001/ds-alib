#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stddef.h>

typedef struct {
    unsigned char *data;    // 调用者提供的数组，不用申请和释放
    int capacity; // 实际最多存capacity - 1
    int front;
    int rear;    
} ring_buffer;

int rb_init(ring_buffer *rb, unsigned char *storage, int capacity);
int rb_write(ring_buffer *rb, unsigned char byte);
int rb_read(ring_buffer *rb, unsigned char *out);
int rb_empty(const ring_buffer *rb);
int rb_full(const ring_buffer *rb);
size_t rb_size(const ring_buffer *rb);

#endif

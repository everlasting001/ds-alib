#ifndef CIRCULAR_LIST_H
#define CIRCULAR_LIST_H

// 这里只用了尾指针,而且没有用虚拟头指针,是单向循环链表
#include <stddef.h>   /* size_t */

typedef struct cnode{
    void *data;
    struct cnode *next;
} cnode_t;

typedef struct {
    cnode_t *tail;
    int size;
    size_t elem_size;  
} circular_list;

int cl_init(circular_list *list, size_t elem_size);
void cl_free(circular_list *list);

int cl_push(circular_list *list, const void *elem);       
int cl_push_front(circular_list *list, const void *elem); 
int cl_insert(circular_list *list, int index, const void *elem);
int cl_remove(circular_list *list, int index, void *out);
int cl_get(const circular_list *list, int index, void *out);

int cl_size(const circular_list *list);
int cl_empty(const circular_list *list);
cnode_t *cl_at(const circular_list *list, int index);

#endif
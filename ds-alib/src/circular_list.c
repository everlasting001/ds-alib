#include "../include/circular_list.h"
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * static
 * ========================================================================== */

// 创建节点
static cnode_t *create_node(const circular_list *list, const void *elem) {
    cnode_t *n = (cnode_t *)malloc(sizeof(cnode_t));
    if(!n) return NULL;

    n->data = malloc(list->elem_size);
    if(!n->data) {
        free(n);
        return NULL;
    }

    memcpy(n->data, elem, list->elem_size);
    n->next = NULL;
    return n;
}

// 寻找第 index 个节点的前驱节点
static cnode_t *get_prev_node(const circular_list *list, int index) {
    if(index < 0 || index > list->size || list->size == 0) return NULL;

    if(index == 0) {
        return list->tail;
    }

    cnode_t *p = list->tail->next; // 第一个节点开始
    for(int i = 0; i < index - 1; i++) {
        p = p->next;
    }
    return p;
}

/* ============================================================================
 * api
 * ========================================================================== */

// init
int cl_init(circular_list *list, size_t elem_size) {
    if(!list || elem_size == 0) return 0;

    list->tail = NULL;
    list->size = 0;
    list->elem_size = elem_size;
    return 1;
}

// free
void cl_free(circular_list *list) {
    if (!list || !list->tail) return;

    cnode_t *head = list->tail->next;
    cnode_t *p = head;

    while(p != head) {
        cnode_t *next = p->next;
        free(p->data);
        free(p);
        p = next;
    }

    list->tail = NULL;
    list->size = 0;
}

// Push %From Bottom%
int cl_push(circular_list *list, const void *elem) {
    if (!list || !elem) return 0;

    cnode_t *n = create_node(list, elem);
    if (!n) return 0;

    if(list->size == 0) {
        n->next = n;
        list->tail = n;
    } else {
        n->next = list->tail->next;
        list->tail->next = n;
        list->tail = n;
    }

    list->size++;
    return 1;
}

// Push %From Front%
int cl_push_front(circular_list *list, const void *elem) {
    if (!list || !elem) return 0;

    cnode_t *n = create_node(list, elem);
    if (!n) return 0;

    if(list->size == 0) {
        n->next = n;
        list->tail = n;
    } else {
        n->next = list->tail->next;
        list->tail->next = n;
    }

    list->size++;
    return 1;
}

// Insert   %Index%
int cl_insert(circular_list *list, int index, const void *elem) {
    if (!list || !elem || index < 0 || index > list->size) return 0;
    
    if(index == 0) return cl_push_front(list, elem);
    if(index == list->size) return cl_push(list, elem);

    cnode_t *prev = get_prev_node(list, index);
    if (!prev) return 0;

    cnode_t *n = create_node(list, elem);
    if (!n) return 0;

    n->next = prev->next;
    prev->next = n;

    list->size++;
    return 1;
}

// Remove   %Index%
int cl_remove(circular_list *list, int index, void *out) {
    if (!list || index < 0 || index >= list->size) return 0;    // 这里保证不可能是空表

    cnode_t *target, *prev;

    if (list->size == 1) {
        target = list->tail;
        if (out) memcpy(out, target->data, list->elem_size);
        
        list->tail = NULL; // 变回空表
        free(target->data);
        free(target);
        list->size--;
        return 1;
    }

    if(index == 0) {
        prev = list->tail;
        target = list->tail->next;
        prev->next = target->next;
    } else {
        prev = get_prev_node(list, index);
        target = prev->next;
        prev->next = target->next;

        if(target == list->tail) {
            list->tail = prev;
        }
    }

    if(out) memcpy(out, target->data, list->elem_size);

    free(target->data);
    free(target);
    list->size--;
    return 1;
}

// Get  %Index%
int cl_get(const circular_list *list, int index, void *out) {
    if (!list || !out || index < 0 || index >= list->size) return 0;

    cnode_t *prev = get_prev_node(list, index);
    if (!prev) return 0;

    memcpy(out, prev->next->data, list->elem_size);
    return 1;
}

// Len
int cl_size(const circular_list *list) {
    return list ? list->size : 0;
}

// isEmpty
int cl_empty(const circular_list *list) {
    return !list || list->size == 0;
}

// At
cnode_t *cl_at(const circular_list *list, int index) {
    if (!list || index < 0 || index >= list->size) return NULL;
    cnode_t *prev = get_prev_node(list, index);
    return prev ? prev->next : NULL;
}
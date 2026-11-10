#include "../include/doubly_list.h"
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * static
 * ========================================================================== */

// 创建节点
static dnode_t *create_node(const doubly_list *list, const void *elem) {
    dnode_t *n = (dnode_t *)malloc(sizeof(dnode_t));
    if(!n) return NULL;

    n->data = malloc(list->elem_size);
    if(!n->data) {
        free(n);
        return NULL;
    }

    memcpy(n->data, elem, list->elem_size);
    n->prev = NULL;
    n->next = NULL;
    return n;
}

// 寻找第 index 个节点
static dnode_t*get_node(const doubly_list *list, int index){
    if(index < 0 || index >= list->size) return NULL;
    dnode_t *p = list->head->next;
    for(int i = 0; i < index; i++) {
        p = p->next;
    }
    return p;
}

/* ============================================================================
 * api
 * ========================================================================== */

// init
int dl_init(doubly_list *list, size_t elem_size) {
    if(!list || elem_size == 0) return 0;

    list->head = (dnode_t *)malloc(sizeof(dnode_t));
    if(!list->head) return 0;

    list->head->data = NULL;
    list->head->next = NULL;
    list->head->prev = NULL;

    list->tail = list->head;
    list->size = 0;
    list->elem_size = elem_size;
    return 1;
}

// free
void dl_free(doubly_list *list) {
    if(!list || !list->head) return;

    dnode_t *p = list->head;
    while(p) {
        dnode_t *next = p->next;
        free(p->data);
        free(p);
        p = next;
    }

    list->head = list->tail = NULL;
    list->size = 0;
}

// Push %From Bottom%
int dl_push(doubly_list *list, const void *elem) {
    if (!list || !elem) return 0;

    dnode_t *n = create_node(list, elem);
    if (!n) return 0;

    n->prev = list->tail;
    n->next = NULL;

    list->tail->next = n;
    list->tail = n;

    list->size++;
    return 1;
}

// Push %From Front%
int dl_push_front(doubly_list *list, const void *elem) {
    if (!list || !elem) return 0;

    dnode_t *n = create_node(list, elem);
    if (!n) return 0;

    n->next = list->head->next;
    n->prev = list->head;

    if(list->size == 0) {
        list->tail = n;
    } else {
        list->head->next->prev = n;
    }

    list->head->next = n;

    list->size++;
    return 1;
}

// Insert   %Index%
int dl_insert(doubly_list *list, int index, const void *elem) {
    if (!list || !elem || index < 0 || index > list->size) return 0;

    if (index == 0) return dl_push_front(list, elem);
    if (index == list->size) return dl_push(list, elem);

    dnode_t *target = get_node(list, index);
    if(!target) return 0;

    dnode_t *n = create_node(list, elem);
    if(!n) return 0;

    n->prev = target->prev;
    n->next = target;

    target->prev->next = n;
    target->prev = n;

    list->size++;
    return 1;
}

// Remove   %Index%
int dl_remove(doubly_list *list, int index, void *out) {
    if (!list || index < 0 || index >= list->size) return 0;

    dnode_t *target = get_node(list, index);
    if (!target) return 0;

    if(out) memcpy(out, target->data, list->elem_size);
    
    target->prev->next = target->next;
    
    if(target == list->tail) {
        list->tail = target->prev;
    } else {
        target->next->prev = target->prev;
    }

    free(target->data);
    free(target);

    list->size--;
    return 1;
}

// Get  %Index%
int dl_get(const doubly_list *list, int index, void *out) {
    if (!list || !out || index < 0 || index >= list->size) return 0;

    dnode_t *target = get_node(list, index);
    if(!target) return 0;

    memcpy(out, target->data, list->elem_size);

    return 1;
}

// Len
int dl_size(const doubly_list *list) {
    return list ? list->size : 0;
}

// isEmpty
int dl_empty(const doubly_list *list) {
    return !list || list->size == 0;
}

// At
dnode_t *dl_at(const doubly_list *list, int index) {
    if (!list) return NULL;
    return get_node(list, index);
}
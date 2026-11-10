#include "../include/dcl_list.h"
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * static
 * ========================================================================== */

// 创建节点
static dcl_node_t *create_node(const dcl_list *list, const void *elem) {
    dcl_node_t *n = (dcl_node_t *)malloc(sizeof(dcl_node_t));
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

// 在node前面插入新节点 n
static void link_before(dcl_node_t *node, dcl_node_t *n) {
    n->prev = node->prev;
    n->next = node;

    node->prev->next = n;
    node->prev = n;
}

// 把 node 从链表中摘除，并返回它（但不释放内存）
static dcl_node_t *unlink_node(dcl_node_t *node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
    return node;
}

// 找到第 index 个真实节点
static dcl_node_t *get_node(const dcl_list *list, int index) {
    if (index < 0 || index >= list->size) return NULL;
    
    if (index < list->size / 2) {
        dcl_node_t *p = list->head->next;
        for (int i = 0; i < index; i++) p = p->next;
        return p;
    } else {
        dcl_node_t *p = list->head->prev;
        for (int i = list->size - 1; i > index; i--) p = p->prev;
        return p;
    }

}

/* ============================================================================
 * api
 * ========================================================================== */

// init
int dcl_init(dcl_list *list, size_t elem_size) {
    if (!list || elem_size == 0) return 0;

    list->head = (dcl_node_t *)malloc(sizeof(dcl_node_t));
    if(!list->head) return 0;

    list->head->data = NULL;
    list->head->next = list->head;
    list->head->prev = list->head;

    list->size = 0;
    list->elem_size = elem_size;
    return 1;
}

// free
void dcl_free(dcl_list *list) {
    if (!list || !list->head) return;

    dcl_node_t *p = list->head->next;
    
    while(p != list->head) {
        dcl_node_t *next = p->next;
        free(p->data);
        free(p);
        p = next;
    }

    free(list->head); // 最后释放虚拟头
    list->head = NULL;
    list->size = 0;
}

// Push %From Bottom%
int dcl_push(dcl_list *list, const void *elem) {
    if (!list || !elem) return 0;

    dcl_node_t *n = create_node(list, elem);
    if (!n) return 0;

    link_before(list->head, n);
    list->size++;
    return 1;
}

// Push %From Front%
int dcl_push_front(dcl_list *list, const void *elem) {
    if (!list || !elem) return 0;

    dcl_node_t *n = create_node(list, elem);
    if (!n) return 0;

    link_before(list->head->next, n);
    list->size++;
    return 1;
}

// Insert   %Index%
int dcl_insert(dcl_list *list, int index, const void *elem) {
    if (!list || !elem || index < 0 || index > list->size) return 0;

    if(index == 0) return dcl_push_front(list, elem);
    if(index == list->size) return dcl_push(list, elem);
    
    dcl_node_t *target = get_node(list, index);
    if (!target) return 0;

    dcl_node_t *n = create_node(list, elem);
    if (!n) return 0;

    link_before(target, n);
    list->size++;
    return 1;
}

int dcl_remove(dcl_list *list, int index, void *out) {
    if (!list || index < 0 || index >= list->size) return 0;

    dcl_node_t *target = get_node(list, index);
    if(!target) return 0;

    if(out) memcpy(out, target->data, list->elem_size);

    unlink_node(target);

    free(target->data);
    free(target);
    list->size--;
    return 1;
}

// Get  %Index%
int dcl_get(const dcl_list *list, int index, void *out) {
    if (!list || !out || index < 0 || index >= list->size) return 0;

    dcl_node_t *target = get_node(list, index);
    if(!target) return 0;

    memcpy(out, target->data, list->elem_size);
    return 1;
}

// Len
int dcl_size(const dcl_list *list) {
    return list ? list->size : 0;
}

// isEmpty
int dcl_empty(const dcl_list *list) {
    return !list || list->size == 0;
}

// At
dcl_node_t *dcl_at(const dcl_list *list, int index) {
    if (!list) return NULL;
    return get_node(list, index);
}
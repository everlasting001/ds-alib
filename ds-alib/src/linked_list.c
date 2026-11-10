#include "../include/linked_list.h"
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * static
 * ========================================================================== */

// 创建节点
static node_t *create_node(const linked_list *list, const void *elem){
    node_t *n = (node_t *)malloc(sizeof(node_t));
    if(!n) return NULL;

    n->data = malloc(list->elem_size);
    if(!n->data){
        free(n);
        return NULL;
    }

    memcpy(n->data, elem, list->elem_size);
    n->next = NULL;
    return n;
}

// 寻找第 index 节点的前驱节点
static node_t *get_prev_node(const linked_list *list, int index) {
    if(index < 0 || index > list->size) return NULL;
    node_t *p = list->head;
    for (int i = 0; i < index; i++) {
        p = p->next;
    }
    return p;
}


/* ============================================================================
 * api
 * ========================================================================== */

// init
 int ll_init(linked_list *list, size_t elem_size) {
    if(!list || elem_size == 0) return 0;

    list->head = (node_t *)malloc(sizeof(node_t));
    if(!list->head) return 0;

    list->head->data = NULL;
    list->head->next = NULL;

    list->tail = list->head;
    list->size = 0;
    list->elem_size = elem_size;
    return 1;
}

// free
void ll_free(linked_list *list) {
    if(!list || !list->head) return;

    node_t *p = list->head;
    while(p) {
        node_t *next = p->next;
        free(p->data);
        free(p);
        p = next;
    } // 逐个释放节点

    list->head = list->tail = NULL;
    list->size = 0;
}

// Push %From Bottom%
int ll_push(linked_list *list, const void *elem) {
    if(!list || !elem) return 0;

    node_t *n = create_node(list, elem);
    if(!n) return 0;

    list->tail->next = n;
    list->tail = n;
    list->size++;
    return 1;
}

// Push %From Front%
int ll_push_front(linked_list *list, const void *elem) {
    if(!list || !elem) return 0;

    node_t *n = create_node(list, elem);
    if(!n) return 0;

    n->next = list->head->next;
    list->head->next = n;

    if(list->size == 0) {
        list->tail = n;
    }

    list->size++;
    return 1;
}

// Insert   %Index%
int ll_insert(linked_list *list, int index, const void *elem) {
    if(!list || !elem || index < 0 || index > list->size) return 0;

    // 特判减少遍历时间（尤其是尾指针）
    if(index == 0) return ll_push_front(list, elem);
    if(index == list->size) return ll_push(list, elem);

    node_t *prev = get_prev_node(list, index);
    if(!prev) return 0;

    node_t *n = create_node(list, elem);
    if(!n) return 0;

    n->next = prev->next;
    prev->next = n;
    list->size++;
    return 1;

}

// Remove   %Index%
int ll_remove(linked_list *list, int index, void *out) {
    if(!list || index < 0 || index >= list->size) return 0;

    node_t *prev = get_prev_node(list, index);
    if(!prev) return 0;

    node_t *target = prev->next;

    if(out) memcpy(out, target->data, list->elem_size);

    prev->next = target->next;

    if(target == list->tail) {
        list->tail = prev;
    }

    free(target->data);
    free(target);
    list->size--;
    return 1;
}

// Get  %Index%
int ll_get(const linked_list *list, int index, void *out) {
    if(!list || index < 0 || index >= list->size) return 0;

    node_t *prev = get_prev_node(list, index);
    if(!prev) return 0;

    node_t *target = prev->next;

    if(out) memcpy(out, target->data, list->elem_size);

    return 1;
}

// Len
int ll_size(const linked_list *list) {
    return list ? list->size : 0;
}

// At   %寻找Index对应的节点%
node_t *ll_at(const linked_list *list, int index) {
    if(!list || index < 0 || index >= list->size) return NULL;

    node_t *prev = get_prev_node(list, index);

    return  prev ? prev->next : NULL;
}

// isEmpty
int ll_empty(const linked_list *list){
    return !list || list->size == 0;
}
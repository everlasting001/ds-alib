#ifndef DCL_LIST_H
#define DCL_LIST_H

#include <stddef.h>   /* size_t */

typedef struct dcl_node {
    void *data;
    struct dcl_node *prev;
    struct dcl_node *next;
} dcl_node_t;

typedef struct {
    dcl_node_t *head;
    int         size;
    size_t      elem_size;
} dcl_list;

/* 初始化与销毁 */
int dcl_init(dcl_list *list, size_t elem_size);
void dcl_free(dcl_list *list);

/* 核心操作 */
int dcl_push(dcl_list *list, const void *elem);       /* 尾部插入 */
int dcl_push_front(dcl_list *list, const void *elem); /* 头部插入 */
int dcl_insert(dcl_list *list, int index, const void *elem);
int dcl_remove(dcl_list *list, int index, void *out);
int dcl_get(const dcl_list *list, int index, void *out);

/* 辅助查询 */
int dcl_size(const dcl_list *list);
int dcl_empty(const dcl_list *list);
dcl_node_t *dcl_at(const dcl_list *list, int index);

#endif /* DCL_LIST_H */
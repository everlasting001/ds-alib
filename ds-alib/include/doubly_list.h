#ifndef DOUBLY_LIST_H
#define DOUBLY_LIST_H

#include <stddef.h>

/* 链表节点 */
typedef struct dnode {
    void *data;           /* 指向实际存放数据的堆内存（大小为 elem_size） */
    struct dnode *prev;    /* 前驱 */
    struct dnode *next;    /* 后继 */
} dnode_t;

/* 链表管理结构体 */
typedef struct {
    dnode_t *head;        /* 虚拟头节点 */
    dnode_t *tail;        /* 尾节点指针 */
    int      size;        /* 当前链表中的实际元素个数 */
    size_t   elem_size;   /* 单个元素的字节大小 */
} doubly_list;

/* 初始化与销毁 */
int dl_init(doubly_list *list, size_t elem_size);
void dl_free(doubly_list *list);

/* 核心操作 */
int dl_push(doubly_list *list, const void *elem);       /* 尾部插入 */
int dl_push_front(doubly_list *list, const void *elem); /* 头部插入 */
int dl_insert(doubly_list *list, int index, const void *elem);
int dl_remove(doubly_list *list, int index, void *out);
int dl_get(const doubly_list *list, int index, void *out);

/* 辅助查询 */
int dl_size(const doubly_list *list);
int dl_empty(const doubly_list *list);
dnode_t *dl_at(const doubly_list *list, int index);

#endif
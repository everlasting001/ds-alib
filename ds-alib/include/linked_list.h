#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stddef.h>

/* 链表节点 */
typedef struct node {
    void *data;           /* 指向实际存放数据的堆内存（大小为 elem_size） */
    struct node *next;    /* 指向下一个节点 */
} node_t;

/* 链表管理结构体 */
typedef struct {
    node_t *head;         /* 虚拟头节点，head->next 是第一个真实节点 */
    node_t *tail;         /* 尾节点指针，指向链表中最后一个真实节点 */
    int     size;         /* 当前链表中的实际元素个数 */
    size_t  elem_size;    /* 单个元素的字节大小 */
} linked_list;

/* ----------------------------------------------------------------------------
 * 初始化与销毁
 * -------------------------------------------------------------------------- */

/* 初始化链表，指定元素大小。成功返回 1，失败返回 0 */
int ll_init(linked_list *list, size_t elem_size);

/* 释放整个链表的所有节点及内部数据 */
void ll_free(linked_list *list);

/* ----------------------------------------------------------------------------
 * 核心操作
 * -------------------------------------------------------------------------- */

/* 尾部插入元素。成功返回 1，失败返回 0 (O(1) 效率) */
int ll_push(linked_list *list, const void *elem);

/* 头部插入元素。成功返回 1，失败返回 0 (O(1) 效率) */
int ll_push_front(linked_list *list, const void *elem);

/* 在指定下标 index 处插入元素（index 可取 [0, size]）。
 * 成功返回 1，失败返回 0。O(N) 效率 */
int ll_insert(linked_list *list, int index, const void *elem);

/* 删除指定下标 index 处的元素（index 可取 [0, size-1]）。
 * 如果 out 不为空，则将被删除的数据拷贝到 out。
 * 成功返回 1，失败返回 0。O(N) 效率 */
int ll_remove(linked_list *list, int index, void *out);

/* 获取指定下标 index 处的元素（index 可取 [0, size-1]）。
 * 将数据拷贝到 out 指向的内存中。
 * 成功返回 1，失败返回 0。O(N) 效率 */
int ll_get(const linked_list *list, int index, void *out);

/* ----------------------------------------------------------------------------
 * 辅助与查询
 * -------------------------------------------------------------------------- */

/* 返回当前链表中的元素个数 */
int ll_size(const linked_list *list);

/* 判断链表是否为空（包含对 NULL 的防御） */
int ll_empty(const linked_list *list);

/* 获取下标 index 对应的节点指针（主要供内部或高级遍历使用）。
 * 如果越界或链表为空返回 NULL。 */
node_t *ll_at(const linked_list *list, int index);

#endif
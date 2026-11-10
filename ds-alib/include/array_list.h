/* array_list.h */
#ifndef ARRAY_LIST_H
#define ARRAY_LIST_H

#include <stddef.h>   /* size_t */

typedef struct {
    void *data; // 指向连续内存块（存任意类型元素）
    int last; // 当前元素个数
    int   capacity; // 最大能存多少个元素
    size_t elem_size; // 每个元素占多少字节
}array_list;

/* ----------------------------------------------------------------------------
 * 初始化与销毁
 * -------------------------------------------------------------------------- */

/* 初始化顺序表。
 * elem_size: 单个元素的字节大小（如 sizeof(int)）。
 * init_cap: 初始容量（元素个数），必须 > 0。
 * 成功返回 1，失败返回 0 */
int al_init(array_list *list, size_t elem_size, int init_cap);

/* 释放顺序表内部内存，重置所有状态 */
void al_free(array_list *list);

/* ----------------------------------------------------------------------------
 * 尾部操作
 * -------------------------------------------------------------------------- */

/* 尾部插入元素。成功返回 1，失败返回 0。摊还 O(1) */
int al_push(array_list *list, const void *elem);

/* 删除尾部元素。如果 out 不为空，则将被删元素拷贝到 out。
 * 成功返回 1，失败返回 0 */
int al_pop(array_list *list, void *out);

/* ----------------------------------------------------------------------------
 * 随机访问（按下标）
 * -------------------------------------------------------------------------- */

/* 按下标读取元素（index 取 [0, last-1]），将数据拷贝到 out。
 * 成功返回 1，失败返回 0。O(1) */
int al_get(const array_list *list, int index, void *out);

/* 按下标修改元素（index 取 [0, last-1]），用 elem 覆盖原值。
 * 成功返回 1，失败返回 0。O(1) */
int al_set(array_list *list, int index, const void *elem);

/* ----------------------------------------------------------------------------
 * 中间插入与删除（按 Index）
 * -------------------------------------------------------------------------- */

/* 在下标 index 处插入元素（index 取 [0, last]，允许在尾部追加）。
 * 后续元素会自动后移。成功返回 1，失败返回 0。O(N) */
int al_insert(array_list *list, int index, const void *elem);

/* 删除下标 index 处的元素（index 取 [0, last-1]）。
 * 如果 out 不为空，则将被删元素拷贝到 out。后续元素自动前移。
 * 成功返回 1，失败返回 0。O(N) */
int al_remove(array_list *list, int index, void *out);

/* ----------------------------------------------------------------------------
 * 辅助与查询
 * -------------------------------------------------------------------------- */

/* 清空顺序表（逻辑长度归零，保留已分配内存） */
void al_clear(array_list *list);

/* 返回当前元素个数（NULL 安全） */
int al_size(const array_list *list);

/* 判断顺序表是否为空（NULL 视为空） */
int al_empty(const array_list *list);

/* 获取第 index 个元素的只读地址（不拷贝数据，直接返回底层指针）。
 * 越界或链表为 NULL 时返回 NULL。 */
const void *al_at(const array_list *list, int index);

#endif
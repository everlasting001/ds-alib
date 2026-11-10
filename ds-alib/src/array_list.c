/*顺序表*/
#include "../include/array_list.h"
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * static
 * ========================================================================== */

// 第index个元素的地址
static void *al_elem_ptr(const array_list *list, int index){
    return (char *)list->data + (size_t)index * list->elem_size;
    //指向数组头的指针的地址
}

// 扩容
static int al_grow(array_list *list){
    int new_cap = list->capacity * 2;
    
    void *new_data = realloc(list->data, list->elem_size * (size_t)new_cap);
    if(!new_data) return 0;
    /*realloc :
    把 list->data 指向的这块内存调整到 new_size 字节，
    并保证前 min(旧大小, 新大小) 字节的内容原样保留。*/

    list->data = new_data;
    list->capacity = new_cap;
    return 1;
}
/* ============================================================================
 * api
 * ========================================================================== */

// Init
int al_init(array_list *list, size_t elem_size, int init_cap){
    if(!list || elem_size == 0 || init_cap <= 0) return 0;

    list->data = malloc(elem_size * (size_t)init_cap);
    if(!list->data) return 0; // 内存不足

    list->last = 0;
    list->capacity = init_cap;
    list->elem_size = elem_size;
    return 1;
}

// Free
void al_free(array_list *list){
    if(!list) return ;
    free(list->data); // malloc -> free
    list->data = NULL;
    list->last = 0;
    list->capacity = 0;
    list->elem_size = 0;
}

// Insert   %From Bottom%
int al_push(array_list *list, const void *elem){
    if(!list || !elem) return 0;

    if(list->last == list->capacity && !al_grow(list)) return 0; //扩容，失败返回0

    memcpy(al_elem_ptr(list, list->last), elem, list->elem_size);
    
    list->last++;
    return 1;
}

// Delete   %From Bottom%
int al_pop(array_list *list, void *out){
    if(!list || list->last == 0) return 0;
    
    list->last--;

    if(out){    //调用者需要这个就拷贝，否则直接丢弃
        memcpy(out, al_elem_ptr(list, list->last), list->elem_size);
    }

    return 1;
}

// Get  %From Index%
int al_get(const array_list *list, int index,void *out){
    if(!list || !out || index < 0 || index >= list->last) return 0;
    memcpy(out, al_elem_ptr(list, index), list->elem_size);
    return 1;
}

// Set  %From Index%
int al_set(array_list *list, int index, const void *elem){
    if(!list || !elem || index < 0 || index >= list->last) return 0;
    // 代替原来的值
    memcpy(al_elem_ptr(list, index), elem, list->elem_size);
    return 1;
}

// Insert   %From Index%
int al_insert(array_list *list, int index, const void *elem){
    if(!list || !elem || index < 0 || index > list->last) return 0;
    if(list->last == list->capacity && !al_grow(list)) return 0;

    char *base = (char *)list->data;
    size_t es = list->elem_size;
    char *slot = base + (size_t)index * es;

    memmove(slot + es, slot, es * (size_t)(list->last - index));

    memcpy(slot, elem, es);
    list->last++;
    return 1;
}

// Remove   %From Index%
int al_remove(array_list *list, int index, void *out){
    if(!list || index < 0 || index >= list->last) return 0;
    
    char *base = (char *)list->data;
    size_t es = list->elem_size;
    void *slot = base + (size_t)index * es;

    if(out) memcpy(out, slot, es);
    memmove(slot, slot + es, es * (size_t)(list->last - index - 1));

    list->last--;

    return 1;
}

// Clear    
void al_clear(array_list *list){
    if(list) list->last = 0;
}

// Len
int al_size(const array_list *list){
    return list ? list->last : 0;
}

// isEmpty
int al_empty(const array_list *list){
    return !list || list->last == 0;
}

// GetIndex
const void *al_at(const array_list *list, int index){
    if(!list || index < 0 || index >= list->last) return NULL;
    return al_elem_ptr(list, index);
} // 返回第index元素的地址(API)
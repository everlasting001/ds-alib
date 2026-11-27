#include "../include/seq_string.h"
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * static
 * ========================================================================== */
// TODO: 实现 ss_grow(seq_string *str, int min_cap)。
// 容量至少达到 min_cap，分配时额外预留一个字节给 '\0'。

/* ============================================================================
 * api
 * ========================================================================== */
// 初始化空串
int ss_init(seq_string *str, int init_cap){
    if(!str || init_cap <= 0) return 0;
    
    char *data = malloc(((size_t)init_cap + 1) * sizeof(char));
    if(!data) return 0;

    str->length = 0;
    str->capacity = init_cap;
    str->data = data;
    str->data[0] = '\0';

    return 1;
}

// 释放
void ss_free(seq_string *str){
    if(!str) return ;

    free(str->data);
    str->data = NULL;
    str->length = 0;
    str->capacity = 0;
}

// 赋值
int ss_assign(seq_string *str, const char *text){
    if(!str || !text || !str->data) return 0;

    size_t n = strlen(text);
    if(n > (size_t)str->capacity) return 0;
    for (size_t i = 0; i < n; i++) {
        str->data[i] = text[i];
    }
    
    str->data[n] = '\0';
    str->length = (int)n;

    return 1;
}

// 追加一个字符
int ss_push(seq_string *str, char ch){
    if(!str || !ch || !str->data) return 0;
    
    if (str->length >= str->capacity) return 0;
    int append = str->length + 1;

    str->data[append - 1] = ch;
    str->data[append] = '\0';
    str->length++;

    return 1;
}

// 追加 n 个字节
int ss_append_n(seq_string *str, const char *src, int n){
    if(!str || !str->data || !src || n < 0) return 0;
    
    if(n > str->capacity - str->length) return 0;

    if(memchr(src, '\0', (size_t)n)) return 0;

    for (int i = 0; i < n; i++) {
        ss_push(str, src[i]);
    }
    
    return 1;
}

// 按下标插入
int ss_insert_n(seq_string *str, int index, const char *src, int n){
    if(!str || !str->data || !src || n < 0 || index < 0) return 0;

    int len = str->length;

    if(n > str->capacity - len) return 0;

    if(memchr(src, '\0', (size_t)n)) return 0;

    char *dst = malloc((size_t)(len - index));
    if(!dst) return 0;
    
    for (int i = index; i < len; i++) {
        dst[i-index] = str->data[i];
    }

    for (int i = index; i < index + n; i++) {
        str->data[i] = src[i-index];
    }

    for (int i = index + n; i < len + n; i++) {
        str->data[i] = dst[i-index-n];
    }
    str->data[len + n] = '\0';
    
    return 1;
}

// 按下标删除
int ss_remove_n(seq_string *str, int index, int n){
    // TODO: 检查删除范围，搬移后缀及结束符，再更新长度。
    (void)str;
    (void)index;
    (void)n;
    return 0;
}

// 清空
void ss_clear(seq_string *str){
    // TODO: 保留容量，恢复空串状态。
    (void)str;
}

// 复制到调用者提供的数组
int ss_copy_n(const seq_string *str, int index, char *out, int n){
    // TODO: 检查范围并复制指定字节。
    (void)str;
    (void)index;
    (void)out;
    (void)n;
    return 0;
}

// 提取子串
int ss_substr(const seq_string *str, int index, int n, seq_string *out){
    // TODO: 检查范围和目标串，更新目标串的内容及结束符。
    (void)str;
    (void)index;
    (void)n;
    (void)out;
    return 0;
}

// 查找子串
int ss_find(const seq_string *str, const char *pattern, int start){
    // TODO: 处理空模式串，再从 start 开始逐位置比较。
    (void)str;
    (void)pattern;
    (void)start;
    return -1;
}

// 获取长度
int ss_size(const seq_string *str){
    // TODO: 处理 NULL 并返回长度。
    (void)str;
    return 0;
}

// 判空
int ss_empty(const seq_string *str){
    // TODO: 按头文件约定处理 NULL。
    (void)str;
    return 1;
}

// 获取 C 字符串
const char *ss_c_str(const seq_string *str){
    // TODO: 返回内部数组的只读指针。
    (void)str;
    return NULL;
}

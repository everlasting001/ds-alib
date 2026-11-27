#ifndef SEQ_STRING_H
#define SEQ_STRING_H

typedef struct {
    char *data;   // 模块分配和释放的字符数组
    int length;   // 当前内容字节数，不含 '\0'
    int capacity; // 最多可存的内容字节数，不含 '\0'
} seq_string;

/* 初始化成功后，data 指向 capacity + 1 字节，
 * 且 data[length] == '\0'。内容中不含 '\0'。
 * 除 init 外，需要读写内容的接口均要求串已成功初始化。
 * 返回 1/0 的修改操作在失败时保留原串。 */

/* 初始化为空串，init_cap 必须 > 0。成功返回 1，失败返回 0。 */
int ss_init(seq_string *str, int init_cap);
/* 释放内部内存，将指针和计数重置。 */
void ss_free(seq_string *str);
/* 用以 '\0' 结尾的文本替换原内容。成功返回 1，失败返回 0。 */
int ss_assign(seq_string *str, const char *text);
/* 在末尾追加一个字符。ch 为 '\0' 时失败。 */
int ss_push(seq_string *str, char ch);
/* 在末尾追加 src 的前 n 个字节。成功返回 1，失败返回 0。 */
int ss_append_n(seq_string *str, const char *src, int n);
/* 在 index 处插入 src 的前 n 个字节，index 可等于 length。
 * src 至少有 n 个可读字节，且这 n 个字节中没有 '\0'。
 * assign、append_n、insert_n 的输入不能指向目标串的内部数组。
 * 成功返回 1，失败返回 0。 */
int ss_insert_n(seq_string *str, int index, const char *src, int n);
/* 从 index 开始删除 n 个字节，后续内容前移。
 * 要求 0 <= index <= length 且 0 <= n <= length - index。
 * 成功返回 1，失败返回 0。 */
int ss_remove_n(seq_string *str, int index, int n);
/* 清空内容，保留已分配的内存。 */
void ss_clear(seq_string *str);
/* 从 index 开始复制 n 个字节到 out，不追加 '\0'。
 * out 至少有 n 个可写字节，且不与源串内部数组重叠。
 * 成功返回 1，失败返回 0。 */
int ss_copy_n(const seq_string *str, int index, char *out, int n);
/* 取出从 index 开始的 n 个字节，用它们替换 out 的内容。
 * out 必须是另一个已初始化的顺序串。原串保持不变。
 * copy_n 和 substr 的下标、长度范围与 remove_n 相同。
 * 成功返回 1，失败返回 0。 */
int ss_substr(const seq_string *str, int index, int n, seq_string *out);
/* 从 start 开始查找以 '\0' 结尾的 pattern。
 * 返回第一次匹配的下标，找不到或参数无效时返回 -1。
 * start 的范围为 [0, length]。空模式串返回 start。 */
int ss_find(const seq_string *str, const char *pattern, int start);
/* 返回内容字节数，NULL 返回 0。 */
int ss_size(const seq_string *str);
/* 判断是否为空串，NULL 视为空。 */
int ss_empty(const seq_string *str);
/* 返回内部 C 字符串的只读指针。修改或释放串后应重新获取。 */
const char *ss_c_str(const seq_string *str);

#endif
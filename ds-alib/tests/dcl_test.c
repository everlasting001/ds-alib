#include <stdio.h>
#include "../include/dcl_list.h"

int main() {
    dcl_list list;
    dcl_init(&list, sizeof(int));

    // 1. 测试头插和尾插
    int a = 1, b = 2, c = 3, d = 4;
    dcl_push(&list, &b);      // 2
    dcl_push(&list, &c);      // 2, 3
    dcl_push_front(&list, &a); // 1, 2, 3
    dcl_push(&list, &d);      // 1, 2, 3, 4

    // 2. 遍历打印（验证正反向是否连贯）
    printf("正向遍历: ");
    for (int i = 0; i < dcl_size(&list); i++) {
        int val; dcl_get(&list, i, &val);
        printf("%d -> ", val);
    }
    printf("(回到Head)\n");

    // 3. 测试中间插入和删除
    int insert_val = 99;
    dcl_insert(&list, 2, &insert_val); // 1, 2, 99, 3, 4
    dcl_remove(&list, 0, NULL);        // 删头 2, 99, 3, 4
    dcl_remove(&list, dcl_size(&list)-1, NULL); // 删尾 2, 99, 3

    printf("操作后正向遍历: ");
    for (int i = 0; i < dcl_size(&list); i++) {
        int val; dcl_get(&list, i, &val);
        printf("%d -> ", val);
    }
    printf("(回到Head)\n");

    // 4. 验证反转遍历 (利用 head->prev)
    printf("反向遍历: ");
    dcl_node_t *p = list.head->prev; // 从最后一个真实节点开始
    while (p != list.head) {
        int val = *(int *)p->data;
        printf("%d -> ", val);
        p = p->prev;
    }
    printf("(回到Head)\n");

    dcl_free(&list);
    return 0;
}
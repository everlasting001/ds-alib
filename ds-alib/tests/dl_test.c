#include <stdio.h>
#include <assert.h>
#include "../include/doubly_list.h"

void test_doubly_list() {
    doubly_list list;
    
    // 1. 初始化
    assert(dl_init(&list, sizeof(int)) == 1);
    assert(list.head->next == NULL);
    assert(list.tail == list.head);

    // 2. 尾部插入
    int val = 1;
    for (int i = 0; i < 3; i++) {
        assert(dl_push(&list, &val) == 1);
        val++;
    }
    assert(dl_size(&list) == 3);
    assert(list.tail->next == NULL); // 非循环链表尾部指向 NULL
    assert(list.tail->prev != list.head); // prev 指针要连上

    // 3. 头部插入
    int front = 99;
    assert(dl_push_front(&list, &front) == 1);
    assert(list.head->next->prev == list.head); // 验证新头节点的 prev 指向虚拟头

    // 4. 验证正反向遍历
    // 正向
    dnode_t *p = list.head->next;
    assert(*(int *)p->data == 99);
    p = p->next;
    assert(*(int *)p->data == 1);
    
    // 反向
    p = list.tail;
    assert(*(int *)p->data == 3);
    p = p->prev;
    assert(*(int *)p->data == 2);

    // 5. 中间删除 (重点：验证 prev 和 next 是否被正确跳过)
    assert(dl_remove(&list, 1, NULL) == 1); // 删掉 1
    p = list.head->next; // 现在是 99 -> 2
    assert(*(int *)p->data == 99);
    p = p->next;
    assert(*(int *)p->data == 2);
    assert(p->prev->data != NULL && *(int *)p->prev->data == 99); // 验证 2 的 prev 正确指向 99

    // 6. 删尾 (验证 tail 回退)
    assert(dl_remove(&list, dl_size(&list) - 1, NULL) == 1);
    assert(list.tail->next == NULL);

    dl_free(&list);
    printf("[PASS] Doubly List tests passed.\n");
}

int main() {
    test_doubly_list();
    return 0;
}
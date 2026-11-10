#include <stdio.h>
#include <assert.h>
#include "../include/circular_list.h"

void test_circular_list() {
    circular_list list;
    
    // 1. 初始化
    assert(cl_init(&list, sizeof(int)) == 1);
    assert(cl_empty(&list) == 1);
    assert(list.tail == NULL); // 无虚拟头版本，初始为空

    // 2. 插入唯一节点 (测试自环和 tail 指向)
    int val = 1;
    assert(cl_push(&list, &val) == 1);
    assert(list.tail != NULL);
    assert(list.tail->next == list.tail); // 自环验证

    // 3. 继续插入 (验证闭环是否完整)
    for (int i = 2; i <= 5; i++) {
        assert(cl_push(&list, &val) == 1);
        val++;
    }
    assert(cl_size(&list) == 5);
    assert(list.tail->next->data != NULL); // 首元节点不为空

    // 4. 头插
    int front = 99;
    assert(cl_push_front(&list, &front) == 1);
    int out;
    cl_get(&list, 0, &out);
    assert(out == 99);

    // 5. 遍历验证（手动转一圈，看是否死循环）
    cnode_t *p = list.tail->next;
    int count = 0;
    while (p != list.tail->next || count == 0) {
        count++;
        p = p->next;
        if (count > 100) break; // 防止死循环卡死测试
    }
    assert(count == cl_size(&list));

    // 6. 删除节点 (重点测试删尾和删唯一节点)
    assert(cl_remove(&list, 0, &out) == 1 && out == 99); // 删头
    assert(cl_remove(&list, cl_size(&list) - 1, &out) == 1); // 删尾
    
    // 疯狂删除，直到只剩一个，再删掉最后一个
    while (cl_size(&list) > 0) {
        cl_remove(&list, 0, NULL);
    }
    assert(cl_empty(&list) == 1);
    assert(list.tail == NULL); // 删除干净后，必须变回空表

    cl_free(&list);
    printf("[PASS] Circular Singly List tests passed.\n");
}

int main() {
    test_circular_list();
    return 0;
}
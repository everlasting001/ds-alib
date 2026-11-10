#include <stdio.h>
#include <assert.h>
#include "../include/linked_stack.h"

void dec_to_bin(int num) {
    linked_stack s;
    ls_init(&s, sizeof(int));   //  存余数

    int n = num;
    while(n > 0) {
        int rem = n % 2;
        ls_push(&s, &rem);
        n = n / 2;
    }

    printf("十进制 %d 的二进制是: ", num);
    int bit;
    while(ls_pop(&s, &bit)){
        printf("%d", bit); // 出栈打印
    }
    printf("\n");

    ls_free(&s);
}

int main(){
    dec_to_bin(123);
    dec_to_bin(1565);
    dec_to_bin(10);
    dec_to_bin(42);
    return 0;
}
#include <stdio.h>
#include <assert.h>
#include "../include/linked_queue.h"

int last_remaining(int n, int k){
    linked_queue lq;
    lq_init(&lq, sizeof(int)); 
    
    for(int i = 1; i <= n; i++) {
        if(!lq_push(&lq, &i)) {
            lq_free(&lq);
            return -1;
        }
    }

    while(lq_size(&lq) > 1) {
        for(int i = 0; i < k-1; i++) {
            int out;
            lq_pop(&lq, &out);
            lq_push(&lq, &out);
        }
        lq_pop(&lq, NULL);
    }
    int result;

    if(!lq_front(&lq, &result)) {
        lq_free(&lq);
        return -1;
    }

    lq_free(&lq);
    return result;
}

int main(){
    int n, k;
    scanf("%d %d", &n, &k);
    printf("last_remaining: %d\r\n", last_remaining(n, k));
    return 0;
}
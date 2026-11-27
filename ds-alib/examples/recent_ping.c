#include "../include/linked_queue.h"
#include <stdio.h>
#include <stdlib.h>

int recent_ping(linked_queue *q, int t){
    if(!q || t < 0) return -1;

    if(!lq_push(q, &t)) return -1;

    int oldest;

    while(lq_front(q, &oldest)) {
        if(oldest >= t - 3000) break;   // 此时不用删除

        lq_pop(q, NULL);
    }

    return lq_size(q);
}

int main(void) {
    linked_queue lq;
    if(!lq_init(&lq, sizeof(int))) return 1;

    printf("%d\n", recent_ping(&lq, 1));     // 1
    printf("%d\n", recent_ping(&lq, 100));   // 2
    printf("%d\n", recent_ping(&lq, 3001));  // 3
    printf("%d\n", recent_ping(&lq, 3002));  // 3
    printf("%d\n", recent_ping(&lq, 6002));  // 2

    lq_free(&lq);

    return 0;
}

#include <stdio.h>
#include <string.h>
#include "../include/array_list.h"

/*
gcc -Wall -std=c99 -Iinclude tests/al_test.c src/array_list.c -o build/al_test
*/

int main(){
    int n,m;
    if(scanf("%d %d", &n, &m) != 2) return 1;

    array_list list;
    if(!al_init(&list, sizeof(int), n > 0 ? n : 1)) return 1;

    for (int i = 0; i < n; i++){
        int x;
        scanf("%d", &x);
        al_push(&list, &x);
    }

    char op[16];
    for(int q = 0; q < m; q++){
        if(scanf("%15s", op) != 1) break;

        if(strcmp(op, "PUSH") == 0){
            int x; scanf("%d", &x);
            al_push(&list, &x);
        }else if(strcmp(op, "POP") == 0){
            int x;
            if (al_pop(&list, &x)) printf("%d\n", x);
        }else if(strcmp(op, "GET") == 0){
            int i, x; scanf("%d", &i);
            if (al_get(&list, i, &x)) printf("%d\n", x);
        }else if(strcmp(op, "SET") == 0){
            int i, x; scanf("%d %d", &i, &x);
            al_set(&list, i, &x);
        }else if(strcmp(op, "INSERT") == 0){
            int i, x; scanf("%d %d", &i, &x);
            al_insert(&list, i, &x);
        }else if(strcmp(op, "REMOVE") == 0){
            int i, x; scanf("%d", &i);
            if (al_remove(&list, i, &x)) printf("%d\n", x);
        }else if(strcmp(op, "SIZE") == 0){
            printf("%d\n", al_size(&list));
        }else if(strcmp(op, "CLEAR") == 0){
            al_clear(&list);
        }
    }
    al_free(&list);
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include "../include/array_list.h"

typedef struct {
    int id;
    char name[20];
    int score;
} Student;

void print_students(array_list *list){
    for (int i = 0; i < al_size(list); i++){
        const Student *s = (const Student *)al_at(list, i);
        printf("%d %s %d\n", s->id, s->name, s->score);
    }
}

int cmp(const void *a, const void *b){
    const Student *sa = (const Student *)a;
    const Student *sb = (const Student *)b;
    if(sa->score != sb->score) return sb->score - sa->score; //分数降序
    return sa->id - sb->id;
}

int main(){
    array_list list;
    al_init(&list, sizeof(Student), 10);

    Student s1 = {1, "Tom", 85};
    Student s2 = {2, "Jerry", 92};
    Student s3 = {3, "Spike", 85};

    al_push(&list, &s1);
    al_push(&list, &s2);
    al_push(&list, &s3);

    printf("--- 排序前 ---\n");
    print_students(&list);
    qsort(list.data, list.last, list.elem_size, cmp);
    printf("--- 排序后 ---\n");
    print_students(&list);

    al_free(&list);
    return 0;
}

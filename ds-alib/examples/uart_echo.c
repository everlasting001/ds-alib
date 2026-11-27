#include <stdio.h>
#include "./ring_buffer/ring_buffer.h"

int main(){
    unsigned char storage[128];
    ring_buffer rx;
    
    if(!rb_init(&rx, storage, (int)sizeof(storage))) return 0;

    char ch;
    unsigned char byte;
    int dropped = 0;

    while(scanf("%c", &ch) == 1 && ch != '\n'){
        if(!rb_write(&rx, (unsigned char)ch)){
            dropped++;
        }
    }
    
    while(rb_read(&rx, &byte)) {
        printf("%c", (int)byte);
    }
    printf("\n");

    if(dropped > 0) {
        printf("buffer full error");
    }

    return 0;
}
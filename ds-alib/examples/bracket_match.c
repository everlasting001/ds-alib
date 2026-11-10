#include "../include/stack.h"
#include <stdio.h>
#include <string.h>

int check_brackets(const char *str) {
    stack_t s;
    stack_init(&s, sizeof(char));

    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        char c = str[i];

        if(c == '(' || c == '[' || c == '{') {
            stack_push(&s, &c);
        } else if(c == ')' || c == ']' || c == '}') {
            char top_c;
            if(stack_pop(&s, &top_c) == 0){
                stack_free(&s);
                return 0;
            }
            if( (c == ')' && top_c != '(') ||
                (c == ']' && top_c != '[') ||
                (c == '}' && top_c != '{')
            ){
                stack_free(&s);
                return 0;
            }
        }
    }
    int is_empty = stack_empty(&s);
    stack_free(&s);
    return is_empty;
}

int main(){
    const char *tests[] = {
        "{[()]}",   // 合法
        "{[(])}",   // 非法
        "((()))",   // 合法
        "(()",      // 非法（左括号多了）
        "())",      // 非法（右括号多了）
        "hello"     // 合法（没有括号，视为空匹配）
    };

    for (int i = 0; i < 6; i++) {
        printf("测试字符串: %-10s -> %s\n", tests[i], 
               check_brackets(tests[i]) ? "匹配 (PASS)" : "不匹配 (FAIL)");
    }
    return 0;
}
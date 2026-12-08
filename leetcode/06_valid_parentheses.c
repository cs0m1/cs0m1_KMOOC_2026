/* 20. Valid Parentheses: https://leetcode.com/problems/valid-parentheses/ */
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

bool isValid(char* s) {
    size_t n = strlen(s);
    char *stack = (char *)malloc(n + 1);
    int top = -1;
    bool valid = true;
    for (size_t i = 0; i < n && valid; ++i) {
        char c = s[i];
        if (c == '(' || c == '[' || c == '{') {
            stack[++top] = c;
        } else if (top < 0) {
            valid = false;
        } else {
            char open = stack[top--];
            valid = (c == ')' && open == '(') || (c == ']' && open == '[') || (c == '}' && open == '{');
        }
    }
    if (top != -1) {
        valid = false;
    }
    free(stack);
    return valid;
}

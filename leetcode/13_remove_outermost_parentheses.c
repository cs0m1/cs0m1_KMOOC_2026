/* 1021. Remove Outermost Parentheses: https://leetcode.com/problems/remove-outermost-parentheses/ */
#include <stdlib.h>
#include <string.h>

/*
 * A verem helyett elég a mélységét (a nyitott zárójelek számát) számolni.
 * Egy zárójel akkor külső, ha nyitásnál 0 volt a mélység, illetve zárásnál 0-ra csökken.
 */
char* removeOuterParentheses(char* s) {
    size_t n = strlen(s);
    char *result = (char *)malloc(n + 1);
    size_t k = 0;
    int depth = 0;
    for (size_t i = 0; i < n; ++i) {
        if (s[i] == '(') {
            if (depth > 0) {
                result[k++] = '(';
            }
            depth++;
        } else {
            depth--;
            if (depth > 0) {
                result[k++] = ')';
            }
        }
    }
    result[k] = '\0';
    return result;
}

#include "common.h"
#include "../13_remove_outermost_parentheses.c"
static void check(const char *s, const char *e) { char *r = removeOuterParentheses((char *)s); CHECK(strcmp(r, e) == 0); free(r); }
int main(void) {
    check("(()())(())", "()()()"); check("(()())(())(()(()))", "()()()()(())"); check("()()", "");
    check("()", ""); check("((()))", "(())");
    return finish("13 Remove Outermost Parentheses");
}

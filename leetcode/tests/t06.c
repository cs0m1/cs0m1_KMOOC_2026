#include "common.h"
#include "../06_valid_parentheses.c"
int main(void) {
    CHECK(isValid("()") == true); CHECK(isValid("()[]{}") == true); CHECK(isValid("(]") == false);
    CHECK(isValid("([])") == true); CHECK(isValid("([)]") == false); CHECK(isValid("{[]}") == true);
    CHECK(isValid("(") == false); CHECK(isValid(")") == false); CHECK(isValid("((") == false);
    CHECK(isValid("){") == false); CHECK(isValid("]") == false); CHECK(isValid("(((([]))))") == true);
    return finish("06 Valid Parentheses");
}

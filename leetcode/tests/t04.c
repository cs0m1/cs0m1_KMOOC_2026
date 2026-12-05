#include "common.h"
#include "../04_contains_duplicate.c"
int main(void) {
    int a[] = {1, 2, 3, 1}; CHECK(containsDuplicate(a, 4) == true);
    int b[] = {1, 2, 3, 4}; CHECK(containsDuplicate(b, 4) == false);
    int c[] = {1, 1, 1, 3, 3, 4, 3, 2, 4, 2}; CHECK(containsDuplicate(c, 10) == true);
    int d[] = {5}; CHECK(containsDuplicate(d, 1) == false);
    int e[] = {INT_MIN, INT_MAX, 0}; CHECK(containsDuplicate(e, 3) == false);
    int f[] = {-1000000000, 1000000000, -1000000000}; CHECK(containsDuplicate(f, 3) == true);
    return finish("04 Contains Duplicate");
}

#include "common.h"
#include "../09_merge_two_sorted_lists.c"
static void check(const int *a, int na, const int *b, int nb, const int *e, int ne) {
    struct ListNode *m = mergeTwoLists(makeList(a, na), makeList(b, nb));
    CHECK(listEquals(m, e, ne)); freeList(m);
}
int main(void) {
    int a[] = {1, 2, 4}, b[] = {1, 3, 4}, e[] = {1, 1, 2, 3, 4, 4}; check(a, 3, b, 3, e, 6);
    check(NULL, 0, NULL, 0, NULL, 0);
    int z[] = {0}; check(NULL, 0, z, 1, z, 1); check(z, 1, NULL, 0, z, 1);
    int c[] = {-100, 5, 100}, d[] = {-101, -100}, f[] = {-101, -100, -100, 5, 100}; check(c, 3, d, 2, f, 5);
    return finish("09 Merge Two Sorted Lists");
}

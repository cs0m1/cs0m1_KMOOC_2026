#include "common.h"
#include "../11_binary_linked_list_to_integer.c"
static int run(const int *v, int n) { struct ListNode *l = makeList(v, n); int r = getDecimalValue(l); freeList(l); return r; }
int main(void) {
    int a[] = {1, 0, 1}; CHECK(run(a, 3) == 5);
    int b[] = {0}; CHECK(run(b, 1) == 0);
    int c[30]; for (int i = 0; i < 30; ++i) c[i] = 1; CHECK(run(c, 30) == (1 << 30) - 1);   /* max. 30 csomópont */
    int d[] = {0, 0, 1, 1}; CHECK(run(d, 4) == 3);
    return finish("11 Binary Linked List to Integer");
}

#include "common.h"
#include "../17_sum_of_left_leaves.c"
static int run(const int *v, int n) { struct TreeNode *t = makeTree(v, n); int r = sumOfLeftLeaves(t); freeTree(t); return r; }
int main(void) {
    int a[] = {3, 9, 20, NUL, NUL, 15, 7}; CHECK(run(a, LEN(a)) == 24);
    int b[] = {1}; CHECK(run(b, 1) == 0);
    int c[] = {1, 2, 3, 4, 5}; CHECK(run(c, LEN(c)) == 4);
    int d[] = {1, NUL, 2, 3}; CHECK(run(d, LEN(d)) == 3);   /* jobb gyerek bal levele */
    int e[] = {-9, -3, 2, NUL, 4, 4, 0, -6, NUL, -5}; CHECK(run(e, LEN(e)) == -11);
    return finish("17 Sum of Left Leaves");
}

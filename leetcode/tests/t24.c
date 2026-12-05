#include "common.h"
#include "../24_sort_array_by_parity.c"
static void check(int *v, int n) {
    int size = -1; int *r = sortArrayByParity(v, n, &size); CHECK(size == n);
    int firstOdd = n; for (int i = 0; i < n; ++i) if (r[i] % 2 != 0) { firstOdd = i; break; }
    for (int i = firstOdd; i < n; ++i) CHECK(r[i] % 2 != 0);                 /* páros, ..., páratlan, ... */
    int cv[5001] = {0}, cr[5001] = {0}; for (int i = 0; i < n; ++i) { cv[v[i]]++; cr[r[i]]++; }
    CHECK(arrayEquals(cv, cr, 5001));                                         /* ugyanazok az elemek */
    free(r);
}
int main(void) {
    int a[] = {3, 1, 2, 4}; check(a, 4);
    int b[] = {0}; check(b, 1);
    int c[] = {1, 3, 5}; check(c, 3);
    int d[] = {2, 4, 6}; check(d, 3);
    srand(5); int e[100]; for (int t = 0; t < 500; ++t) { int n = 1 + rand() % 100; for (int i = 0; i < n; ++i) e[i] = rand() % 5001; check(e, n); }
    return finish("24 Sort Array By Parity");
}

#include "common.h"
#include "../26_sort_an_array.c"
static int cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }
static int big[50000], ref[50000];
static void check(int *v, int n) {
    memcpy(ref, v, sizeof(int) * (size_t)n); qsort(ref, (size_t)n, sizeof(int), cmp);
    int size = -1; int *r = sortArray(v, n, &size); CHECK(size == n && arrayEquals(r, ref, n)); free(r);
}
int main(void) {
    int a[] = {5, 2, 3, 1}; check(a, 4);
    int b[] = {5, 1, 1, 2, 0, 0}; check(b, 6);
    int c[] = {-50000}; check(c, 1);
    srand(7);
    for (int t = 0; t < 300; ++t) { int n = 1 + rand() % 300; for (int i = 0; i < n; ++i) big[i] = rand() % 100001 - 50000; check(big, n); }
    for (int i = 0; i < 50000; ++i) { big[i] = 2; } check(big, 50000);                       /* csupa egyforma */
    for (int i = 0; i < 50000; ++i) { big[i] = 50000 - 2 * i; } check(big, 50000);           /* fordítva rendezett */
    for (int i = 0; i < 50000; ++i) { big[i] = rand() % 100001 - 50000; } check(big, 50000); /* max. méret */
    return finish("26 Sort an Array");
}

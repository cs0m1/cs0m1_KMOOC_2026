#include "common.h"
#include "../25_height_checker.c"
static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }
static int brute(const int *h, int n) { int s[100]; memcpy(s, h, sizeof(int) * (size_t)n); qsort(s, (size_t)n, sizeof(int), cmp);
    int c = 0; for (int i = 0; i < n; ++i) c += s[i] != h[i]; return c; }
int main(void) {
    int a[] = {1, 1, 4, 2, 1, 3}; CHECK(heightChecker(a, 6) == 3);
    int b[] = {5, 1, 2, 3, 4}; CHECK(heightChecker(b, 5) == 5);
    int c[] = {1, 2, 3, 4, 5}; CHECK(heightChecker(c, 5) == 0);
    int d[] = {100}; CHECK(heightChecker(d, 1) == 0);
    srand(6); int e[100]; for (int t = 0; t < 3000; ++t) { int n = 1 + rand() % 100; for (int i = 0; i < n; ++i) e[i] = 1 + rand() % 100; CHECK(heightChecker(e, n) == brute(e, n)); }
    return finish("25 Height Checker");
}

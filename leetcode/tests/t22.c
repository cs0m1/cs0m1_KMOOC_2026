#include "common.h"
#include "../22_binary_search.c"
int main(void) {
    int a[] = {-1, 0, 3, 5, 9, 12}; CHECK(search(a, 6, 9) == 4); CHECK(search(a, 6, 2) == -1);
    CHECK(search(a, 6, -1) == 0); CHECK(search(a, 6, 12) == 5); CHECK(search(a, 6, 13) == -1); CHECK(search(a, 6, -5) == -1);
    int b[] = {5}; CHECK(search(b, 1, 5) == 0); CHECK(search(b, 1, -5) == -1);
    int c[100]; for (int n = 1; n <= 100; ++n) { for (int i = 0; i < n; ++i) c[i] = 2 * i;
        for (int t = -1; t <= 2 * n; ++t) CHECK(search(c, n, t) == (t >= 0 && t % 2 == 0 && t < 2 * n ? t / 2 : -1)); }
    return finish("22 Binary Search");
}

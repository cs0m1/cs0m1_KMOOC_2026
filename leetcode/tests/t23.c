#include "common.h"
#include "../23_merge_sorted_array.c"
int main(void) {
    int a[] = {1, 2, 3, 0, 0, 0}, b[] = {2, 5, 6}, e[] = {1, 2, 2, 3, 5, 6}; merge(a, 6, 3, b, 3, 3); CHECK(arrayEquals(a, e, 6));
    int c[] = {1}; merge(c, 1, 1, NULL, 0, 0); CHECK(c[0] == 1);
    int d[] = {0}, f[] = {1}; merge(d, 1, 0, f, 1, 1); CHECK(d[0] == 1);
    int g[] = {4, 5, 6, 0, 0, 0}, h[] = {1, 2, 3}, eg[] = {1, 2, 3, 4, 5, 6}; merge(g, 6, 3, h, 3, 3); CHECK(arrayEquals(g, eg, 6));
    int i[] = {-1, 0, 0, 0}, j[] = {-1, -1, 0}, ei[] = {-1, -1, -1, 0}; merge(i, 4, 1, j, 3, 3); CHECK(arrayEquals(i, ei, 4));
    return finish("23 Merge Sorted Array");
}

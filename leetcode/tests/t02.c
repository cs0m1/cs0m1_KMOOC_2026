#include "common.h"
#include "../02_majority_element.c"
int main(void) {
    int a[] = {3, 2, 3}; CHECK(majorityElement(a, LEN(a)) == 3);
    int b[] = {2, 2, 1, 1, 1, 2, 2}; CHECK(majorityElement(b, LEN(b)) == 2);
    int c[] = {7}; CHECK(majorityElement(c, 1) == 7);
    int d[] = {-1, 5, -1}; CHECK(majorityElement(d, 3) == -1);
    srand(1);
    for (int t = 0; t < 2000; ++t) {           /* véletlen tömbök, amelyekben van többségi elem */
        int n = 1 + rand() % 50, maj = rand() % 5 - 2, v[50], k = n / 2 + 1;
        for (int i = 0; i < n; ++i) v[i] = i < k ? maj : rand() % 5 - 2;
        for (int i = n - 1; i > 0; --i) { int j = rand() % (i + 1), x = v[i]; v[i] = v[j]; v[j] = x; }
        CHECK(majorityElement(v, n) == maj);
    }
    return finish("02 Majority Element");
}

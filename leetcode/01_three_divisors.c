/* 1952. Three Divisors: https://leetcode.com/problems/three-divisors/ */
#include <stdbool.h>

bool isThree(int n) {
    int count = 0;
    for (int d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            count += (d * d == n) ? 1 : 2;
            if (count > 3) {
                return false;
            }
        }
    }
    return count == 3;
}

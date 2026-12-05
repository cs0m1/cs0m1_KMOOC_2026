#include "common.h"
#include "../01_three_divisors.c"
static bool brute(int n) { int c = 0; for (int d = 1; d <= n; ++d) if (n % d == 0) c++; return c == 3; }
int main(void) {
    CHECK(isThree(2) == false); CHECK(isThree(4) == true); CHECK(isThree(1) == false);
    CHECK(isThree(9) == true); CHECK(isThree(16) == false); CHECK(isThree(9409) == true);  /* 97^2 */
    for (int n = 1; n <= 10000; ++n) CHECK(isThree(n) == brute(n));
    return finish("01 Three Divisors");
}

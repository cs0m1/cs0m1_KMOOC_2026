#include "common.h"
#include "../27_number_of_recent_calls.c"
int main(void) {
    RecentCounter *rc = recentCounterCreate();        /* a LeetCode példája */
    CHECK(recentCounterPing(rc, 1) == 1); CHECK(recentCounterPing(rc, 100) == 2);
    CHECK(recentCounterPing(rc, 3001) == 3); CHECK(recentCounterPing(rc, 3002) == 3);
    recentCounterFree(rc);
    rc = recentCounterCreate();                       /* 10^4 ping, összevetve a definícióval */
    static int ts[10000]; int t = 0; srand(8);
    for (int i = 0; i < 10000; ++i) {
        t += 1 + rand() % 700; ts[i] = t; int expected = 0;
        for (int j = 0; j <= i; ++j) expected += ts[j] >= t - 3000;
        CHECK(recentCounterPing(rc, t) == expected);
    }
    recentCounterFree(rc);
    return finish("27 Number of Recent Calls");
}

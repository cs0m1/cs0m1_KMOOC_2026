#include "common.h"
#include "../12_design_authentication_manager.c"
int main(void) {
    /* a LeetCode példája */
    AuthenticationManager *m = authenticationManagerCreate(5);
    authenticationManagerRenew(m, "aaa", 1);
    authenticationManagerGenerate(m, "aaa", 2);
    CHECK(authenticationManagerCountUnexpiredTokens(m, 6) == 1);
    authenticationManagerGenerate(m, "bbb", 7);
    authenticationManagerRenew(m, "aaa", 8);          /* aaa 7-kor lejárt: nem újítható */
    authenticationManagerRenew(m, "bbb", 10);         /* bbb 12-ig él -> 15-ig */
    CHECK(authenticationManagerCountUnexpiredTokens(m, 15) == 0);
    authenticationManagerFree(m);
    /* lejárat pontosan a megújítás idejében: már lejártnak számít */
    m = authenticationManagerCreate(3);
    authenticationManagerGenerate(m, "x", 1);         /* lejár 4-kor */
    authenticationManagerRenew(m, "x", 4);
    CHECK(authenticationManagerCountUnexpiredTokens(m, 5) == 0);
    authenticationManagerGenerate(m, "y", 6);         /* 9 */
    authenticationManagerGenerate(m, "z", 7);         /* 10 */
    authenticationManagerRenew(m, "y", 8);            /* 11 */
    CHECK(authenticationManagerCountUnexpiredTokens(m, 9) == 2);
    CHECK(authenticationManagerCountUnexpiredTokens(m, 10) == 1);
    CHECK(authenticationManagerCountUnexpiredTokens(m, 11) == 0);
    authenticationManagerRenew(m, "nope", 12);        /* nem létező token: semmi */
    authenticationManagerGenerate(m, "abcde", 13);
    CHECK(authenticationManagerCountUnexpiredTokens(m, 14) == 1);
    authenticationManagerFree(m);                     /* élő tokennel is fel kell szabadítani */
    return finish("12 Design Authentication Manager");
}

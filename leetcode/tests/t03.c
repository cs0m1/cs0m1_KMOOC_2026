#include "common.h"
#include "../03_add_binary.c"
static void check(const char *a, const char *b, const char *expected) {
    char *r = addBinary((char *)a, (char *)b);
    CHECK(strcmp(r, expected) == 0);
    if (strcmp(r, expected) != 0) printf("    %s + %s = %s (várt: %s)\n", a, b, r, expected);
    free(r);
}
static void toBin(unsigned v, char *out) {
    char tmp[40]; int k = 0;
    do { tmp[k++] = (char)('0' + v % 2); v /= 2; } while (v);
    for (int i = 0; i < k; ++i) out[i] = tmp[k - 1 - i];
    out[k] = '\0';
}
int main(void) {
    check("11", "1", "100"); check("1010", "1011", "10101"); check("0", "0", "0");
    check("1", "0", "1"); check("0", "1", "1"); check("1", "1", "10"); check("111", "111", "1110");
    for (unsigned x = 0; x < 300; ++x) for (unsigned y = 0; y < 300; y += 7) {
        char a[40], b[40], e[40]; toBin(x, a); toBin(y, b); toBin(x + y, e); check(a, b, e);
    }
    char big[10001]; memset(big, '1', 10000); big[10000] = '\0';   /* 10^4 hosszú bemenet */
    char *r = addBinary(big, "1"); CHECK(strlen(r) == 10001 && r[0] == '1' && r[10000] == '0'); free(r);
    return finish("03 Add Binary");
}

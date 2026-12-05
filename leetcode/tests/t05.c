#include "common.h"
#include "../05_baseball_game.c"
int main(void) {
    char *a[] = {"5", "2", "C", "D", "+"}; CHECK(calPoints(a, LEN(a)) == 30);
    char *b[] = {"5", "-2", "4", "C", "D", "9", "+", "+"}; CHECK(calPoints(b, LEN(b)) == 27);
    char *c[] = {"1", "C"}; CHECK(calPoints(c, LEN(c)) == 0);
    char *d[] = {"-30000"}; CHECK(calPoints(d, 1) == -30000);
    return finish("05 Baseball Game");
}

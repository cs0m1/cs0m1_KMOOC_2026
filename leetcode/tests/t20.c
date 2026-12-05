#include "common.h"
#include "../20_keyboard_row.c"
static void check(char **w, int n, const char **e, int ne) {
    int size = -1; char **r = findWords(w, n, &size);
    CHECK(size == ne);
    for (int i = 0; i < size && i < ne; ++i) CHECK(strcmp(r[i], e[i]) == 0);
    for (int i = 0; i < size; ++i) free(r[i]);
    free(r);
}
int main(void) {
    char *a[] = {"Hello", "Alaska", "Dad", "Peace"}; const char *ea[] = {"Alaska", "Dad"}; check(a, 4, ea, 2);
    char *b[] = {"omk"}; check(b, 1, NULL, 0);
    char *c[] = {"adsdf", "sfd"}; const char *ec[] = {"adsdf", "sfd"}; check(c, 2, ec, 2);
    char *d[] = {"QWERTY", "zXcV", "a", "qaz"}; const char *ed[] = {"QWERTY", "zXcV", "a"}; check(d, 4, ed, 3);
    return finish("20 Keyboard Row");
}

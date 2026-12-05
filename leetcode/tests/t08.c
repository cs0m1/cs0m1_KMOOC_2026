#include "common.h"
#include "../08_students_unable_to_eat_lunch.c"
static int byCounting(int *st, int n, int *sw) {
    int c[2] = {0, 0}; for (int i = 0; i < n; ++i) c[st[i]]++;
    for (int i = 0; i < n; ++i) { if (c[sw[i]] == 0) return n - i; c[sw[i]]--; }
    return 0;
}
int main(void) {
    int s1[] = {1, 1, 0, 0}, w1[] = {0, 1, 0, 1}; CHECK(countStudents(s1, 4, w1, 4) == 0);
    int s2[] = {1, 1, 1, 0, 0, 1}, w2[] = {1, 0, 0, 0, 1, 1}; CHECK(countStudents(s2, 6, w2, 6) == 3);
    int s3[] = {0}, w3[] = {1}; CHECK(countStudents(s3, 1, w3, 1) == 1);
    srand(3);
    for (int t = 0; t < 5000; ++t) {
        int n = 1 + rand() % 100, st[100], sw[100];
        for (int i = 0; i < n; ++i) { st[i] = rand() % 2; sw[i] = rand() % 2; }
        CHECK(countStudents(st, n, sw, n) == byCounting(st, n, sw));
    }
    return finish("08 Students Unable to Eat Lunch");
}

/* 1700. Number of Students Unable to Eat Lunch: https://leetcode.com/problems/number-of-students-unable-to-eat-lunch/ */
#include <stdlib.h>

/*
 * Szimuláció körkörös sorral (a diákok sora) és veremmel (a szendvicsek, a teteje: sandwiches[top]).
 * Ha egymás után a sor összes diákja továbbadta a szendvicset, senki nem fogja elvenni: vége.
 * (Gyorsabb változat: megszámolni, hány diák kér 0-t és 1-et; ugyanazt adja.)
 */
int countStudents(int* students, int studentsSize, int* sandwiches, int sandwichesSize) {
    (void)sandwichesSize;                         /* ugyanannyi, mint a diákok száma */
    int n = studentsSize;
    int *queue = (int *)malloc(sizeof(int) * (size_t)n);
    for (int i = 0; i < n; ++i) {
        queue[i] = students[i];
    }
    int front = 0;
    int size = n;
    int top = 0;
    int refusedInARow = 0;
    while (size > 0 && refusedInARow < size) {
        int student = queue[front];
        front = (front + 1) % n;                  /* dequeue */
        if (student == sandwiches[top]) {
            size--;
            top++;
            refusedInARow = 0;
        } else {
            queue[(front + size - 1) % n] = student;   /* enqueue a sor végére */
            refusedInARow++;
        }
    }
    free(queue);
    return size;
}

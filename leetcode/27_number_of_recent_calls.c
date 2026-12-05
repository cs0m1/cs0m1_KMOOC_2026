/* 933. Number of Recent Calls: https://leetcode.com/problems/number-of-recent-calls/ */
#include <stdlib.h>

/*
 * Egyszerű sor: minden ping a sor végére kerül, az elejéről kivesszük a t - 3000-nél régebbieket.
 * Legfeljebb 10^4 ping van, ezért a sor sosem telik be (nem kell körkörös).
 */
#define MAX_CALLS 10000

typedef struct {
    int pings[MAX_CALLS];
    int front;
    int rear;
} RecentCounter;

RecentCounter* recentCounterCreate() {
    RecentCounter *obj = (RecentCounter *)malloc(sizeof(RecentCounter));
    obj->front = 0;
    obj->rear = -1;
    return obj;
}

int recentCounterPing(RecentCounter* obj, int t) {
    obj->pings[++obj->rear] = t;                  /* enqueue */
    while (obj->pings[obj->front] < t - 3000) {
        obj->front++;                             /* dequeue: kiesett a [t - 3000, t] ablakból */
    }
    return obj->rear - obj->front + 1;
}

void recentCounterFree(RecentCounter* obj) {
    free(obj);
}

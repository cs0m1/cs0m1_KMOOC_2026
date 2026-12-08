/* 933. Number of Recent Calls: https://leetcode.com/problems/number-of-recent-calls/ */
#include <stdlib.h>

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
    obj->pings[++obj->rear] = t;
    while (obj->pings[obj->front] < t - 3000) {
        obj->front++;
    }
    return obj->rear - obj->front + 1;
}

void recentCounterFree(RecentCounter* obj) {
    free(obj);
}

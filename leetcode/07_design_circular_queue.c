/* 622. Design Circular Queue: https://leetcode.com/problems/design-circular-queue/ */
#include <stdbool.h>
#include <stdlib.h>

/* A kurzus körkörös sora: front = rear = -1, ha üres; az indexek % capacity-vel körbeérnek. */
typedef struct {
    int capacity;
    int front;
    int rear;
    int *elements;
} MyCircularQueue;

MyCircularQueue* myCircularQueueCreate(int k) {
    MyCircularQueue *obj = (MyCircularQueue *)malloc(sizeof(MyCircularQueue));
    obj->capacity = k;
    obj->front = obj->rear = -1;
    obj->elements = (int *)malloc(sizeof(int) * (size_t)k);
    return obj;
}

bool myCircularQueueIsEmpty(MyCircularQueue* obj) {
    return obj->front == -1;
}

bool myCircularQueueIsFull(MyCircularQueue* obj) {
    return !myCircularQueueIsEmpty(obj) && (obj->rear + 1) % obj->capacity == obj->front;
}

bool myCircularQueueEnQueue(MyCircularQueue* obj, int value) {
    if (myCircularQueueIsFull(obj)) {
        return false;
    }
    if (myCircularQueueIsEmpty(obj)) {
        obj->front = 0;
    }
    obj->rear = (obj->rear + 1) % obj->capacity;
    obj->elements[obj->rear] = value;
    return true;
}

bool myCircularQueueDeQueue(MyCircularQueue* obj) {
    if (myCircularQueueIsEmpty(obj)) {
        return false;
    }
    if (obj->front == obj->rear) {
        obj->front = obj->rear = -1;              /* az utolsó elem is kiment */
    } else {
        obj->front = (obj->front + 1) % obj->capacity;
    }
    return true;
}

int myCircularQueueFront(MyCircularQueue* obj) {
    return myCircularQueueIsEmpty(obj) ? -1 : obj->elements[obj->front];
}

int myCircularQueueRear(MyCircularQueue* obj) {
    return myCircularQueueIsEmpty(obj) ? -1 : obj->elements[obj->rear];
}

void myCircularQueueFree(MyCircularQueue* obj) {
    free(obj->elements);
    free(obj);
}

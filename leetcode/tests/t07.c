#include "common.h"
#include "../07_design_circular_queue.c"
int main(void) {
    MyCircularQueue *q = myCircularQueueCreate(3);       /* a LeetCode példája */
    CHECK(myCircularQueueEnQueue(q, 1) == true); CHECK(myCircularQueueEnQueue(q, 2) == true);
    CHECK(myCircularQueueEnQueue(q, 3) == true); CHECK(myCircularQueueEnQueue(q, 4) == false);
    CHECK(myCircularQueueRear(q) == 3); CHECK(myCircularQueueIsFull(q) == true);
    CHECK(myCircularQueueDeQueue(q) == true); CHECK(myCircularQueueEnQueue(q, 4) == true);
    CHECK(myCircularQueueRear(q) == 4); CHECK(myCircularQueueFront(q) == 2);
    myCircularQueueFree(q);
    q = myCircularQueueCreate(1);                         /* egyelemű sor, üres sor */
    CHECK(myCircularQueueFront(q) == -1); CHECK(myCircularQueueRear(q) == -1);
    CHECK(myCircularQueueDeQueue(q) == false); CHECK(myCircularQueueIsEmpty(q) == true);
    CHECK(myCircularQueueEnQueue(q, 7) == true); CHECK(myCircularQueueIsFull(q) == true);
    CHECK(myCircularQueueEnQueue(q, 8) == false); CHECK(myCircularQueueFront(q) == 7);
    CHECK(myCircularQueueDeQueue(q) == true); CHECK(myCircularQueueIsEmpty(q) == true);
    CHECK(myCircularQueueEnQueue(q, 9) == true); CHECK(myCircularQueueRear(q) == 9);
    myCircularQueueFree(q);
    /* összevetés egy egyszerű modellel, sok véletlen művelettel */
    srand(2);
    for (int t = 0; t < 200; ++t) {
        int k = 1 + rand() % 6, model[1000], mf = 0, mr = 0;
        q = myCircularQueueCreate(k);
        for (int op = 0; op < 300; ++op) {
            int size = mr - mf;
            if (rand() % 2) { int v = rand() % 1000; bool ok = myCircularQueueEnQueue(q, v);
                CHECK(ok == (size < k)); if (size < k) model[mr++] = v; }
            else { bool ok = myCircularQueueDeQueue(q); CHECK(ok == (size > 0)); if (size > 0) mf++; }
            size = mr - mf;
            CHECK(myCircularQueueFront(q) == (size ? model[mf] : -1));
            CHECK(myCircularQueueRear(q) == (size ? model[mr - 1] : -1));
            CHECK(myCircularQueueIsEmpty(q) == (size == 0)); CHECK(myCircularQueueIsFull(q) == (size == k));
            if (mr > 900) break;
        }
        myCircularQueueFree(q);
    }
    return finish("07 Design Circular Queue");
}

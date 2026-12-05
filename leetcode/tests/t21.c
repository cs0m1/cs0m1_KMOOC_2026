#include "common.h"
#include "../21_design_hashmap.c"
int main(void) {
    MyHashMap *m = myHashMapCreate();                 /* a LeetCode példája */
    myHashMapPut(m, 1, 1); myHashMapPut(m, 2, 2);
    CHECK(myHashMapGet(m, 1) == 1); CHECK(myHashMapGet(m, 3) == -1);
    myHashMapPut(m, 2, 1); CHECK(myHashMapGet(m, 2) == 1);
    myHashMapRemove(m, 2); CHECK(myHashMapGet(m, 2) == -1);
    myHashMapFree(m);
    /* összevetés egy sima tömbbel (kulcs 0..10^6), ütköző kulcsokkal is (k, k+1009, ...) */
    static int model[1000001]; for (int i = 0; i <= 1000000; ++i) model[i] = -1;
    m = myHashMapCreate(); srand(4);
    for (int op = 0; op < 20000; ++op) {
        int key = (rand() % 2) ? rand() % 20 * 1009 + 5 : rand() % 1000001;
        int what = rand() % 3;
        if (what == 0) { int v = rand() % 1000001; myHashMapPut(m, key, v); model[key] = v; }
        else if (what == 1) { myHashMapRemove(m, key); model[key] = -1; }
        else CHECK(myHashMapGet(m, key) == model[key]);
    }
    CHECK(myHashMapGet(m, 0) == model[0]); CHECK(myHashMapGet(m, 1000000) == model[1000000]);
    myHashMapFree(m);
    return finish("21 Design HashMap");
}

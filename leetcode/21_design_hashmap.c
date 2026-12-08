/* 706. Design HashMap: https://leetcode.com/problems/design-hashmap/ */
#include <stdlib.h>

#define BUCKETS 1009

typedef struct HashNode {
    int key;
    int value;
    struct HashNode *next;
} HashNode;

typedef struct {
    HashNode *buckets[BUCKETS];
} MyHashMap;

MyHashMap* myHashMapCreate() {
    return (MyHashMap *)calloc(1, sizeof(MyHashMap));
}

void myHashMapPut(MyHashMap* obj, int key, int value) {
    HashNode **bucket = &obj->buckets[key % BUCKETS];
    for (HashNode *p = *bucket; p; p = p->next) {
        if (p->key == key) {
            p->value = value;
            return;
        }
    }
    HashNode *node = (HashNode *)malloc(sizeof(HashNode));
    node->key = key;
    node->value = value;
    node->next = *bucket;
    *bucket = node;
}

int myHashMapGet(MyHashMap* obj, int key) {
    for (HashNode *p = obj->buckets[key % BUCKETS]; p; p = p->next) {
        if (p->key == key) {
            return p->value;
        }
    }
    return -1;
}

void myHashMapRemove(MyHashMap* obj, int key) {
    HashNode **link = &obj->buckets[key % BUCKETS];
    while (*link) {
        if ((*link)->key == key) {
            HashNode *removed = *link;
            *link = removed->next;
            free(removed);
            return;
        }
        link = &(*link)->next;
    }
}

void myHashMapFree(MyHashMap* obj) {
    for (int i = 0; i < BUCKETS; ++i) {
        while (obj->buckets[i]) {
            HashNode *next = obj->buckets[i]->next;
            free(obj->buckets[i]);
            obj->buckets[i] = next;
        }
    }
    free(obj);
}

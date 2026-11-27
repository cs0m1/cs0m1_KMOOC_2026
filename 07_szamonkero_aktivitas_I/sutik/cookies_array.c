#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "constants.h"
#include "cookies_array.h"

void createArray(int capacity, CookiesArray *pArray) {
    pArray->capacity = capacity;
    pArray->size = 0;
    pArray->elements = (Cookies_t*)calloc(pArray->capacity, sizeof(Cookies_t));
    if (!pArray->elements) {
        printf("%s\n", MEMORY_ALLOCATION_ERROR_MESSAGE);
        exit(MEMORY_ALLOCATION_ERROR_CODE);
    }
}

bool isFull(CookiesArray array) {
    return array.size == array.capacity;
}

bool isEmpty(CookiesArray array) {
    return array.size == 0;
}

void printArray(CookiesArray array) {
    if (isEmpty(array)) {
        printf("%s\n", EMPTY_MESSAGE);
        return;
    }
    printf("A tömb elemei (%d/%d):\n", array.size, array.capacity);
    for (int i = 0; i < array.size; ++i) {
        printf("[%d] ", i);
        printCookiesDetails(array.elements[i]);
    }
}

Cookies_t getItemAt(CookiesArray array, int position) {
    Cookies_t invalid = {"", -1, EDES};
    if (isEmpty(array)) {
        printf("%s\n", EMPTY_MESSAGE);
        return invalid;
    }
    if (position < 0 || position >= array.size) {
        printf("%s: %d (helyes: 0..%d)\n", INVALID_POSITION_MESSAGE, position, array.size - 1);
        return invalid;
    }
    return array.elements[position];
}

void insertFirst(CookiesArray *pArray, Cookies_t item) {
    if (isFull(*pArray)) {
        printf("%s, cannot insert: %s\n", FULL_MESSAGE, item.name);
        return;
    }
    for (int i = pArray->size; i > 0; --i) {
        pArray->elements[i] = pArray->elements[i - 1];
    }
    pArray->elements[0] = item;
    pArray->size++;
}

void insertLast(CookiesArray *pArray, Cookies_t item) {
    if (isFull(*pArray)) {
        printf("%s, cannot insert: %s\n", FULL_MESSAGE, item.name);
        return;
    }
    pArray->elements[pArray->size++] = item;
}

int search(CookiesArray pArray, Cookies_t item) {
    if (isEmpty(pArray)) {
        printf("%s\n", EMPTY_MESSAGE);
        return -1;
    }
    for (int i = 0; i < pArray.size; ++i) {
        if (strcmp(pArray.elements[i].name, item.name) == 0) {
            return i;
        }
    }
    return -1;
}

bool update(CookiesArray *pArray, int position, Cookies_t newItem) {
    if (isEmpty(*pArray)) {
        printf("%s\n", EMPTY_MESSAGE);
        return false;
    }
    if (position < 0 || position >= pArray->size) {
        printf("%s: %d (helyes: 0..%d)\n", INVALID_POSITION_MESSAGE, position, pArray->size - 1);
        return false;
    }
    pArray->elements[position] = newItem;
    return true;
}

void deallocateArray(CookiesArray *pArray) {
    free(pArray->elements);
    pArray->elements = NULL;
    pArray->capacity = pArray->size = 0;
}

/* 912. Sort an Array: https://leetcode.com/problems/sort-an-array/ */
#include <stdlib.h>
#include <string.h>

/*
 * Összefésülő rendezés (merge sort): mindig O(n log n), beépített rendezés nélkül.
 * (A gyorsrendezés a LeetCode sok egyforma elemet tartalmazó tesztjein O(n^2)-re lassulhat.)
 */
static void mergeSort(int *array, int *temp, int low, int high) {
    if (low >= high) {
        return;
    }
    int middle = low + (high - low) / 2;
    mergeSort(array, temp, low, middle);
    mergeSort(array, temp, middle + 1, high);

    int i = low;
    int j = middle + 1;
    int k = low;
    while (i <= middle && j <= high) {
        temp[k++] = (array[i] <= array[j]) ? array[i++] : array[j++];   /* <=: stabil */
    }
    while (i <= middle) {
        temp[k++] = array[i++];
    }
    while (j <= high) {
        temp[k++] = array[j++];
    }
    memcpy(array + low, temp + low, sizeof(int) * (size_t)(high - low + 1));
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* sortArray(int* nums, int numsSize, int* returnSize) {
    int *result = (int *)malloc(sizeof(int) * (size_t)numsSize);
    int *temp = (int *)malloc(sizeof(int) * (size_t)numsSize);
    memcpy(result, nums, sizeof(int) * (size_t)numsSize);
    mergeSort(result, temp, 0, numsSize - 1);
    free(temp);
    *returnSize = numsSize;
    return result;
}

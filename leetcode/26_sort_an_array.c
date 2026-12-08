/* 912. Sort an Array: https://leetcode.com/problems/sort-an-array/ */
#include <stdlib.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* sortArray(int* nums, int numsSize, int* returnSize) {
    int min = nums[0];
    int max = nums[0];
    for (int i = 1; i < numsSize; ++i) {
        if (nums[i] < min) {
            min = nums[i];
        }
        if (nums[i] > max) {
            max = nums[i];
        }
    }
    int range = max - min + 1;
    int *count = (int *)calloc((size_t)range, sizeof(int));
    for (int i = 0; i < numsSize; ++i) {
        count[nums[i] - min]++;
    }

    int *result = (int *)malloc(sizeof(int) * (size_t)numsSize);
    int k = 0;
    for (int v = 0; v < range; ++v) {
        for (int c = count[v]; c > 0; --c) {
            result[k++] = min + v;
        }
    }
    free(count);
    *returnSize = numsSize;
    return result;
}

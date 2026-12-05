/* 905. Sort Array By Parity: https://leetcode.com/problems/sort-array-by-parity/ */
#include <stdlib.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 * A páros számok elölről, a páratlanok hátulról töltik az új tömböt. O(n).
 */
int* sortArrayByParity(int* nums, int numsSize, int* returnSize) {
    int *result = (int *)malloc(sizeof(int) * (size_t)numsSize);
    int left = 0;
    int right = numsSize - 1;
    for (int i = 0; i < numsSize; ++i) {
        if (nums[i] % 2 == 0) {
            result[left++] = nums[i];
        } else {
            result[right--] = nums[i];
        }
    }
    *returnSize = numsSize;
    return result;
}

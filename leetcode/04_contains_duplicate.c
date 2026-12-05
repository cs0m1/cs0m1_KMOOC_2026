/* 217. Contains Duplicate: https://leetcode.com/problems/contains-duplicate/ */
#include <stdbool.h>
#include <stdlib.h>

static int compareInts(const void *x, const void *y) {
    int a = *(const int *)x;
    int b = *(const int *)y;
    return (a > b) - (a < b);   /* nem csordul túl, mint az a - b */
}

/* Rendezés után az egyforma elemek egymás mellé kerülnek. O(n log n). */
bool containsDuplicate(int* nums, int numsSize) {
    qsort(nums, (size_t)numsSize, sizeof(int), compareInts);
    for (int i = 1; i < numsSize; ++i) {
        if (nums[i] == nums[i - 1]) {
            return true;
        }
    }
    return false;
}

/* 217. Contains Duplicate: https://leetcode.com/problems/contains-duplicate/ */
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

bool containsDuplicate(int* nums, int numsSize) {
    int bits = 1;
    while ((1 << bits) < 2 * numsSize) {
        bits++;
    }
    size_t mask = ((size_t)1 << bits) - 1;
    int *keys = (int *)malloc(sizeof(int) * (mask + 1));
    bool *used = (bool *)calloc(mask + 1, sizeof(bool));

    bool duplicate = false;
    for (int i = 0; i < numsSize && !duplicate; ++i) {
        size_t slot = ((uint32_t)nums[i] * UINT32_C(2654435769)) >> (32 - bits);
        while (used[slot] && keys[slot] != nums[i]) {
            slot = (slot + 1) & mask;
        }
        if (used[slot]) {
            duplicate = true;
        } else {
            used[slot] = true;
            keys[slot] = nums[i];
        }
    }
    free(keys);
    free(used);
    return duplicate;
}

/* 169. Majority Element: https://leetcode.com/problems/majority-element/ */

int majorityElement(int* nums, int numsSize) {
    int candidate = nums[0];
    int count = 0;
    for (int i = 0; i < numsSize; ++i) {
        if (count == 0) {
            candidate = nums[i];
        }
        count += (nums[i] == candidate) ? 1 : -1;
    }
    return candidate;
}

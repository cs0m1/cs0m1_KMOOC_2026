/* 108. Convert Sorted Array to Binary Search Tree:
 * https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/ */
#include <stdlib.h>

/**
 * Definition for a binary tree node (a LeetCode adja, ne másold be):
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */

/* A középső elem lesz a gyökér, a bal fele a bal, a jobb fele a jobb részfa: így kiegyensúlyozott. */
static struct TreeNode* build(int *nums, int low, int high) {
    if (low > high) {
        return NULL;
    }
    int middle = low + (high - low) / 2;
    struct TreeNode *node = (struct TreeNode *)malloc(sizeof(struct TreeNode));
    node->val = nums[middle];
    node->left = build(nums, low, middle - 1);
    node->right = build(nums, middle + 1, high);
    return node;
}

struct TreeNode* sortedArrayToBST(int* nums, int numsSize) {
    return build(nums, 0, numsSize - 1);
}

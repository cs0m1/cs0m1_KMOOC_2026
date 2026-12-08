/* 404. Sum of Left Leaves: https://leetcode.com/problems/sum-of-left-leaves/ */
#include <stdbool.h>
#include <stddef.h>

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */

static int sumLeft(struct TreeNode *node, bool isLeft) {
    if (!node) {
        return 0;
    }
    if (!node->left && !node->right) {
        return isLeft ? node->val : 0;
    }
    return sumLeft(node->left, true) + sumLeft(node->right, false);
}

int sumOfLeftLeaves(struct TreeNode* root) {
    return sumLeft(root, false);
}

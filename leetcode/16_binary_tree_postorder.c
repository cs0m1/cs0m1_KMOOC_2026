/* 145. Binary Tree Postorder Traversal: https://leetcode.com/problems/binary-tree-postorder-traversal/ */
#include <stdlib.h>

/**
 * Definition for a binary tree node (a LeetCode adja, ne másold be):
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */

static int countNodes(struct TreeNode *node) {
    return node ? 1 + countNodes(node->left) + countNodes(node->right) : 0;
}

/* Postorder: bal részfa, jobb részfa, gyökér. */
static void fillPostorder(struct TreeNode *node, int *result, int *index) {
    if (!node) {
        return;
    }
    fillPostorder(node->left, result, index);
    fillPostorder(node->right, result, index);
    result[(*index)++] = node->val;
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* postorderTraversal(struct TreeNode* root, int* returnSize) {
    int count = countNodes(root);
    int *result = (int *)malloc(sizeof(int) * (size_t)(count > 0 ? count : 1));
    *returnSize = 0;
    fillPostorder(root, result, returnSize);
    return result;
}

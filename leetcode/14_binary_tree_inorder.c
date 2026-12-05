/* 94. Binary Tree Inorder Traversal: https://leetcode.com/problems/binary-tree-inorder-traversal/ */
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

/* Inorder: bal részfa, gyökér, jobb részfa. */
static void fillInorder(struct TreeNode *node, int *result, int *index) {
    if (!node) {
        return;
    }
    fillInorder(node->left, result, index);
    result[(*index)++] = node->val;
    fillInorder(node->right, result, index);
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* inorderTraversal(struct TreeNode* root, int* returnSize) {
    int count = countNodes(root);
    int *result = (int *)malloc(sizeof(int) * (size_t)(count > 0 ? count : 1));
    *returnSize = 0;
    fillInorder(root, result, returnSize);
    return result;
}

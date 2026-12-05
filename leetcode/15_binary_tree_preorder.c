/* 144. Binary Tree Preorder Traversal: https://leetcode.com/problems/binary-tree-preorder-traversal/ */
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

/* Preorder: gyökér, bal részfa, jobb részfa. */
static void fillPreorder(struct TreeNode *node, int *result, int *index) {
    if (!node) {
        return;
    }
    result[(*index)++] = node->val;
    fillPreorder(node->left, result, index);
    fillPreorder(node->right, result, index);
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* preorderTraversal(struct TreeNode* root, int* returnSize) {
    int count = countNodes(root);
    int *result = (int *)malloc(sizeof(int) * (size_t)(count > 0 ? count : 1));
    *returnSize = 0;
    fillPreorder(root, result, returnSize);
    return result;
}

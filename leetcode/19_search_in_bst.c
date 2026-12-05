/* 700. Search in a Binary Search Tree: https://leetcode.com/problems/search-in-a-binary-search-tree/ */
#include <stddef.h>

/**
 * Definition for a binary tree node (a LeetCode adja, ne másold be):
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */

/* Keresőfában kisebb értéknél balra, nagyobbnál jobbra megyünk. O(h). */
struct TreeNode* searchBST(struct TreeNode* root, int val) {
    while (root && root->val != val) {
        root = (val < root->val) ? root->left : root->right;
    }
    return root;
}

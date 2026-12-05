#include "common.h"
#include "../18_sorted_array_to_bst.c"
static int height(struct TreeNode *t) { if (!t) return 0; int l = height(t->left), r = height(t->right); return 1 + (l > r ? l : r); }
static bool balanced(struct TreeNode *t) { if (!t) return true; int d = height(t->left) - height(t->right); return d >= -1 && d <= 1 && balanced(t->left) && balanced(t->right); }
static void inorderTo(struct TreeNode *t, int *out, int *k) { if (!t) return; inorderTo(t->left, out, k); out[(*k)++] = t->val; inorderTo(t->right, out, k); }
static void check(int *v, int n) {
    struct TreeNode *t = sortedArrayToBST(v, n); int out[200], k = 0; inorderTo(t, out, &k);
    CHECK(k == n && arrayEquals(out, v, n)); CHECK(balanced(t)); freeTree(t);
}
int main(void) {
    int a[] = {-10, -3, 0, 5, 9}; check(a, 5);
    int b[] = {1, 3}; check(b, 2);
    int c[] = {0}; check(c, 1);
    int d[200]; for (int n = 1; n <= 200; ++n) { for (int i = 0; i < n; ++i) d[i] = i * 3 - 100; check(d, n); }
    return finish("18 Sorted Array to BST");
}

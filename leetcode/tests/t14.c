#include "common.h"
#include "../14_binary_tree_inorder.c"
static void check(const int *v, int n, const int *e, int ne) {
    struct TreeNode *t = makeTree(v, n); int size = -1; int *r = inorderTraversal(t, &size);
    CHECK(size == ne && arrayEquals(r, e, ne)); free(r); freeTree(t);
}
int main(void) {
    int a[] = {1, NUL, 2, 3}, ea[] = {1, 3, 2}; check(a, LEN(a), ea, 3);
    int b[] = {1, 2, 3, 4, 5, NUL, 8, NUL, NUL, 6, 7, 9}, eb[] = {4, 2, 6, 5, 7, 1, 3, 9, 8}; check(b, LEN(b), eb, 9);
    check(NULL, 0, NULL, 0);
    int c[] = {1}, ec[] = {1}; check(c, 1, ec, 1);
    return finish("14 Binary Tree Inorder Traversal");
}

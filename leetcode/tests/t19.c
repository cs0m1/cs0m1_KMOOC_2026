#include "common.h"
#include "../19_search_in_bst.c"
int main(void) {
    int a[] = {4, 2, 7, 1, 3}; struct TreeNode *t = makeTree(a, LEN(a));
    struct TreeNode *r = searchBST(t, 2); CHECK(r && r->val == 2 && r->left->val == 1 && r->right->val == 3);
    CHECK(searchBST(t, 5) == NULL); CHECK(searchBST(t, 4) == t); CHECK(searchBST(t, 7)->val == 7);
    CHECK(searchBST(NULL, 1) == NULL);
    freeTree(t);
    return finish("19 Search in a BST");
}

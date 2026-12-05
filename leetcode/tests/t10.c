#include "common.h"
#include "../10_palindrome_linked_list.c"
static bool run(const int *v, int n) { struct ListNode *l = makeList(v, n); bool r = isPalindrome(l); freeList(l); return r; }
int main(void) {
    int a[] = {1, 2, 2, 1}; CHECK(run(a, 4) == true);
    int b[] = {1, 2}; CHECK(run(b, 2) == false);
    int c[] = {7}; CHECK(run(c, 1) == true);
    int d[] = {1, 2, 3, 2, 1}; CHECK(run(d, 5) == true);
    int e[] = {1, 2, 3, 1}; CHECK(run(e, 4) == false);
    int f[] = {1, 1, 2, 1}; CHECK(run(f, 4) == false);
    return finish("10 Palindrome Linked List");
}

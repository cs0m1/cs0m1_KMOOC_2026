/* 234. Palindrome Linked List: https://leetcode.com/problems/palindrome-linked-list/ */
#include <stdbool.h>
#include <stdlib.h>

/**
 * Definition for singly-linked list (a LeetCode adja, ne másold be):
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

/* Az értékeket tömbbe másoljuk, majd két mutatóval összevetjük az elejét és a végét. O(n). */
bool isPalindrome(struct ListNode* head) {
    int length = 0;
    for (struct ListNode *p = head; p; p = p->next) {
        length++;
    }
    int *values = (int *)malloc(sizeof(int) * (size_t)(length > 0 ? length : 1));
    int i = 0;
    for (struct ListNode *p = head; p; p = p->next) {
        values[i++] = p->val;
    }
    bool palindrome = true;
    for (int left = 0, right = length - 1; left < right; ++left, --right) {
        if (values[left] != values[right]) {
            palindrome = false;
            break;
        }
    }
    free(values);
    return palindrome;
}

/* 234. Palindrome Linked List: https://leetcode.com/problems/palindrome-linked-list/ */
#include <stdbool.h>
#include <stddef.h>

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

static struct ListNode* reverseList(struct ListNode *head) {
    struct ListNode *previous = NULL;
    while (head) {
        struct ListNode *next = head->next;
        head->next = previous;
        previous = head;
        head = next;
    }
    return previous;
}

bool isPalindrome(struct ListNode* head) {
    if (!head) {
        return true;
    }
    struct ListNode *slow = head;
    struct ListNode *fast = head;
    while (fast->next && fast->next->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    struct ListNode *secondHalf = reverseList(slow->next);

    bool palindrome = true;
    for (struct ListNode *p = head, *q = secondHalf; q; p = p->next, q = q->next) {
        if (p->val != q->val) {
            palindrome = false;
            break;
        }
    }
    slow->next = reverseList(secondHalf);
    return palindrome;
}

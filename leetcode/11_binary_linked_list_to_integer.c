/* 1290. Convert Binary Number in a Linked List to Integer:
 * https://leetcode.com/problems/convert-binary-number-in-a-linked-list-to-integer/ */

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

int getDecimalValue(struct ListNode* head) {
    int value = 0;
    for (struct ListNode *p = head; p; p = p->next) {
        value = value * 2 + p->val;
    }
    return value;
}

/* 1290. Convert Binary Number in a Linked List to Integer:
 * https://leetcode.com/problems/convert-binary-number-in-a-linked-list-to-integer/ */

/**
 * Definition for singly-linked list (a LeetCode adja, ne másold be):
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

/* Horner-elrendezés: minden új bitnél az eddigi érték kétszereséhez adjuk a bitet. */
int getDecimalValue(struct ListNode* head) {
    int value = 0;
    for (struct ListNode *p = head; p; p = p->next) {
        value = value * 2 + p->val;
    }
    return value;
}

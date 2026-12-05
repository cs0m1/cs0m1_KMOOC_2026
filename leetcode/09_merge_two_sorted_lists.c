/* 21. Merge Two Sorted Lists: https://leetcode.com/problems/merge-two-sorted-lists/ */
#include <stdlib.h>

/**
 * Definition for singly-linked list (a LeetCode adja, ne másold be):
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

/* Strázsa (dummy) fejelem: mindig a kisebbik fejet fűzzük a lista végére. Új csomópont nincs. */
struct ListNode* mergeTwoLists(struct ListNode* list1, struct ListNode* list2) {
    struct ListNode dummy = {.val = 0, .next = NULL};
    struct ListNode *tail = &dummy;
    while (list1 && list2) {
        if (list1->val <= list2->val) {
            tail->next = list1;
            list1 = list1->next;
        } else {
            tail->next = list2;
            list2 = list2->next;
        }
        tail = tail->next;
    }
    tail->next = list1 ? list1 : list2;          /* a maradék már rendezett */
    return dummy.next;
}

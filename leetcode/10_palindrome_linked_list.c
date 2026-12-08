/* 234. Palindrome Linked List: https://leetcode.com/problems/palindrome-linked-list/ */
#include <stdbool.h>
#include <stddef.h>

/**
 * Definition for singly-linked list (a LeetCode adja, ne másold be):
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

/* Megfordítja a listát (a next mutatókat visszafelé állítja), és visszaadja az új fejet. */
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

/*
 * O(1) extra memória: lassú és gyors mutatóval megkeressük a lista közepét, megfordítjuk a második felét,
 * és a két felet az elejüktől összevetjük. A végén a második felet visszafordítjuk, így a lista ép marad. O(n).
 */
bool isPalindrome(struct ListNode* head) {
    if (!head) {
        return true;
    }
    /* a gyors kétszer annyit lép: amikor a végére ér, a lassú az első fél utolsó elemén áll */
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
    slow->next = reverseList(secondHalf);         /* visszaállítjuk az eredeti listát */
    return palindrome;
}

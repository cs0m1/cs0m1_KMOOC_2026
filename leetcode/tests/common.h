/* Közös tesztsegéd: a LeetCode által adott struktúrák, lista/fa építők, CHECK, szivárgásfigyelés. */
#ifndef LC_COMMON_H
#define LC_COMMON_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>

struct ListNode { int val; struct ListNode *next; };
struct TreeNode { int val; struct TreeNode *left; struct TreeNode *right; };

int liveAllocations(void);            /* leakcheck.c: malloc/calloc/realloc/free számláló */

static int failures = 0;
static int checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; \
    printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); } } while (0)
#define LEN(a) ((int)(sizeof(a) / sizeof((a)[0])))
#define NUL INT_MIN                   /* "null" a LeetCode-os szintenkénti fa-leírásban */

static inline struct ListNode *makeList(const int *values, int n) {
    struct ListNode *head = NULL, **tail = &head;
    for (int i = 0; i < n; ++i) {
        *tail = malloc(sizeof(struct ListNode));
        (*tail)->val = values[i];
        (*tail)->next = NULL;
        tail = &(*tail)->next;
    }
    return head;
}
static inline void freeList(struct ListNode *head) {
    while (head) { struct ListNode *next = head->next; free(head); head = next; }
}
static inline bool listEquals(struct ListNode *head, const int *values, int n) {
    for (int i = 0; i < n; ++i, head = head->next) {
        if (!head || head->val != values[i]) return false;
    }
    return head == NULL;
}
static inline struct TreeNode *newTreeNode(int val) {
    struct TreeNode *node = malloc(sizeof(struct TreeNode));
    node->val = val; node->left = node->right = NULL;
    return node;
}
/* LeetCode-os szintenkénti leírásból fa, pl. {3,9,20,NUL,NUL,15,7} */
static inline struct TreeNode *makeTree(const int *v, int n) {
    if (n == 0 || v[0] == NUL) return NULL;
    struct TreeNode **queue = malloc(sizeof(*queue) * (size_t)n);
    int head = 0, tail = 0, i = 1;
    struct TreeNode *root = newTreeNode(v[0]);
    queue[tail++] = root;
    while (i < n && head < tail) {
        struct TreeNode *node = queue[head++];
        if (i < n && v[i] != NUL) { node->left = newTreeNode(v[i]); queue[tail++] = node->left; }
        i++;
        if (i < n && v[i] != NUL) { node->right = newTreeNode(v[i]); queue[tail++] = node->right; }
        i++;
    }
    free(queue);
    return root;
}
static inline void freeTree(struct TreeNode *root) {
    if (!root) return;
    freeTree(root->left); freeTree(root->right); free(root);
}
static inline bool arrayEquals(const int *a, const int *b, int n) {
    for (int i = 0; i < n; ++i) if (a[i] != b[i]) return false;
    return true;
}
static inline int finish(const char *name) {
    int live = liveAllocations();
    if (live != 0) { failures++; printf("  FAIL memória: %d foglalás nincs felszabadítva\n", live); }
    printf("%s  %-36s %4d ellenőrzés\n", failures ? "FAIL" : "ok  ", name, checks);
    return failures ? 1 : 0;
}
#endif

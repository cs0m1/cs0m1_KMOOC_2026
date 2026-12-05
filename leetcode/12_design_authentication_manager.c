/* 1797. Design Authentication Manager: https://leetcode.com/problems/design-authentication-manager/ */
#include <stdlib.h>
#include <string.h>

/*
 * A tokenek egyszeresen láncolt listában vannak (azonosító + lejárati idő).
 * A currentTime szigorúan nő, ezért egy lejárt token sosem lesz újra érvényes:
 * a lejártakat a megújítás és a számolás előtt kitöröljük a listából.
 * Egy token a lejárati idejében már lejártnak számít (expiresAt > currentTime kell).
 */
typedef struct TokenNode {
    char id[6];                                   /* tokenId hossza 1..5 */
    int expiresAt;
    struct TokenNode *next;
} TokenNode;

typedef struct {
    int timeToLive;
    TokenNode *head;
} AuthenticationManager;

static void removeExpired(AuthenticationManager *obj, int currentTime) {
    TokenNode **link = &obj->head;
    while (*link) {
        if ((*link)->expiresAt <= currentTime) {
            TokenNode *expired = *link;
            *link = expired->next;
            free(expired);
        } else {
            link = &(*link)->next;
        }
    }
}

AuthenticationManager* authenticationManagerCreate(int timeToLive) {
    AuthenticationManager *obj = (AuthenticationManager *)malloc(sizeof(AuthenticationManager));
    obj->timeToLive = timeToLive;
    obj->head = NULL;
    return obj;
}

void authenticationManagerGenerate(AuthenticationManager* obj, char* tokenId, int currentTime) {
    TokenNode *node = (TokenNode *)malloc(sizeof(TokenNode));
    strncpy(node->id, tokenId, sizeof(node->id) - 1);
    node->id[sizeof(node->id) - 1] = '\0';
    node->expiresAt = currentTime + obj->timeToLive;
    node->next = obj->head;                       /* beszúrás a lista elejére */
    obj->head = node;
}

void authenticationManagerRenew(AuthenticationManager* obj, char* tokenId, int currentTime) {
    removeExpired(obj, currentTime);
    for (TokenNode *p = obj->head; p; p = p->next) {
        if (strcmp(p->id, tokenId) == 0) {
            p->expiresAt = currentTime + obj->timeToLive;
            return;
        }
    }
}

int authenticationManagerCountUnexpiredTokens(AuthenticationManager* obj, int currentTime) {
    removeExpired(obj, currentTime);
    int count = 0;
    for (TokenNode *p = obj->head; p; p = p->next) {
        count++;
    }
    return count;
}

void authenticationManagerFree(AuthenticationManager* obj) {
    while (obj->head) {
        TokenNode *next = obj->head->next;
        free(obj->head);
        obj->head = next;
    }
    free(obj);
}

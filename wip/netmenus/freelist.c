/* Fixed-size pools threaded as singly linked lists. */
#include "netmenus.h"

typedef struct Node {
    struct Node *next;
} Node;

typedef struct List {
    Node *free;
    Node *used;
} List;

Node *sub_408540(List *list)
{
    Node *node = list->free;

    if (node) {
        list->free = node->next;
        node->next = list->used;
        list->used = node;
    }
    return node;
}

/* NONMATCHING: one cmp has its operands swapped */
void sub_408560(List *list, Node *node)
{
    Node *prev = list->used;

    if (!prev)
        return;
    if (prev == node) {
        list->used = prev->next;
        prev->next = list->free;
        list->free = prev;
        return;
    }
    for (; prev->next; prev = prev->next) {
        if (prev->next == node) {
            node = prev->next;
            prev->next = node->next;
            node->next = list->free;
            list->free = node;
            return;
        }
    }
}

/* NONMATCHING: the callback is copied to its register before the null test, not after (8 lines) */
void sub_4085A0(List *list, void (*visit)(Node *))
{
    Node *node = list->used;
    Node *next;

    while (node) {
        next = node->next;
        visit(node);
        node = next;
    }
}

/* NONMATCHING: the countdown and the next pointer swap esi and ecx (8 lines) */
void sub_4085C0(List *list, Node *node, int count, int size)
{
    int i;

    list->free = node;
    list->used = 0;
    for (i = count - 1; i > 0; i--) {
        node->next = (Node *)(size + (u8 *)node);
        node = node->next;
    }
    node->next = 0;
}

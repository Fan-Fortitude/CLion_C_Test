//
// Created by Fan on 2026/12/20.
// Extended generic intrusive doubly linked list.
//

#ifndef C_TEST_LIST_H
#define C_TEST_LIST_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

struct xLIST;
struct xLIST_ITEM
{
    uint32_t itemValue;
    struct xLIST_ITEM *next;
    struct xLIST_ITEM *previous;
    void *owner;
    struct xLIST *container;
};

typedef struct xLIST_ITEM ListItem_t;
typedef struct xLIST_ITEM MiniListItem_t;

typedef struct xLIST
{
    uint32_t numOfItems;
    ListItem_t *index;
    MiniListItem_t ListEnd;
} List_t;

/* Initialize before use. Do NOT reinitialize a linked item or nonempty list.
 * No memory allocation, no internal synchronization. Object addresses must
 * remain stable while in use. Never modify links/index/container/count directly.
 * NULL inputs are handled; arbitrary invalid pointers are not supported.
 */
void ListInitialise(List_t *list);
void ListItemInitialise(ListItem_t *item);

/* Value may be changed only when item is detached, preserving sort order. */
bool ListItemSetValue(ListItem_t *item, uint32_t value);
uint32_t ListItemGetValue(const ListItem_t *item);
bool ListItemSetOwner(ListItem_t *item, void *owner);
void *ListItemGetOwner(const ListItem_t *item);
List_t *ListItemGetContainer(const ListItem_t *item);
bool ListItemIsLinked(const ListItem_t *item);

/* Insert an initialized, detached item. Return false if rejected.
 * ListInsertEnd: insert immediately before list->index (original semantics).
 * ListPushBack: insert at actual tail, independent of index.
 * ListInsert: stable ascending order; input list must already be sorted.
 * Reference items for Before/After must be real members (not the sentinel).
 */
bool ListInsertEnd(List_t *list, ListItem_t *newItem);
bool ListPushFront(List_t *list, ListItem_t *newItem);
bool ListPushBack(List_t *list, ListItem_t *newItem);
bool ListInsert(List_t *list, ListItem_t *newItem);
bool ListInsertBefore(List_t *list, ListItem_t *reference, ListItem_t *newItem);
bool ListInsertAfter(List_t *list, ListItem_t *reference, ListItem_t *newItem);

/* Remove detaches a node, but preserves owner and value; never frees memory. */
bool ListRemove(ListItem_t *item);
ListItem_t *ListPopFront(List_t *list);
ListItem_t *ListPopBack(List_t *list);
uint32_t ListClear(List_t *list);

/* Queries; Contains uses the container tag, not a traversal. */
bool ListIsEmpty(const List_t *list);
uint32_t ListGetSize(const List_t *list);
bool ListContains(const List_t *list, const ListItem_t *item);
ListItem_t *ListGetHead(const List_t *list);
ListItem_t *ListGetTail(const List_t *list);
ListItem_t *ListFindByValue(const List_t *list, uint32_t value);
ListItem_t *ListFindByOwner(const List_t *list, const void *owner);

/* Linear traversal: returns NULL at the end; does not change list->index. */
ListItem_t *ListGetNext(const ListItem_t *item);
ListItem_t *ListGetPrevious(const ListItem_t *item);

/* Round-robin traversal: advances index and skips sentinel; wraps at tail. */
void ListResetIndex(List_t *list);
ListItem_t *ListGetNextItem(List_t *list);
void *ListGetNextOwner(List_t *list);

/* O(n) debug check; assumes all referenced addresses are accessible. */
bool ListValidate(const List_t *list);

#ifdef __cplusplus
}
#endif

#endif // C_TEST_LIST_H

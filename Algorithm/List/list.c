//
// Created by Fan on 2026/12/20.
// Extended generic intrusive doubly linked list.
//

#include "list.h"

/* Lightweight check for initialized list objects, not a memory-safety check. */
static bool ListIsReady(const List_t *list)
{
    return list != NULL &&
           list->ListEnd.itemValue == UINT32_MAX &&
           list->ListEnd.owner == NULL &&
           list->ListEnd.container == NULL &&
           list->ListEnd.next != NULL &&
           list->ListEnd.previous != NULL &&
           list->index != NULL;
}

static bool ListItemIsDetached(const ListItem_t *item)
{
    return item != NULL &&
           item->container == NULL &&
           item->next == NULL &&
           item->previous == NULL;
}

/* All insertions share one splice operation. Position may be the sentinel. */
static bool ListLinkBefore(List_t *list, ListItem_t *position, ListItem_t *newItem)
{
    if (!ListIsReady(list) || !ListItemIsDetached(newItem) || position == NULL || position->previous == NULL || list->numOfItems == UINT32_MAX)
    {
        return false;
    }

    if (position != &list->ListEnd && position->container != list)
    {
        return false;
    }

    if (position->previous->next != position)
    {
        return false;
    }

    ListItem_t *previous = position->previous;

    newItem->next = position;
    newItem->previous = previous;
    previous->next = newItem;
    position->previous = newItem;

    newItem->container = list;
    list->numOfItems++;

    return true;
}

void ListInitialise(List_t *list)
{
    if (list == NULL)
    {
        return;
    }

    list->numOfItems = 0;
    list->index = &list->ListEnd;

    list->ListEnd.owner = NULL;
    list->ListEnd.container = NULL;
    list->ListEnd.itemValue = UINT32_MAX;
    list->ListEnd.next = &list->ListEnd;
    list->ListEnd.previous = &list->ListEnd;
}

void ListItemInitialise(ListItem_t *item)
{
    if (item == NULL)
    {
        return;
    }

    item->itemValue = 0;
    item->next = NULL;
    item->previous = NULL;
    item->owner = NULL;
    item->container = NULL;
}

bool ListItemSetValue(ListItem_t *item, uint32_t value)
{
    if (!ListItemIsDetached(item))
    {
        return false;
    }

    item->itemValue = value;
    return true;
}

uint32_t ListItemGetValue(const ListItem_t *item)
{
    return item != NULL ? item->itemValue : 0;
}

bool ListItemSetOwner(ListItem_t *item, void *owner)
{
    if (!ListItemIsDetached(item) && !ListItemIsLinked(item))
    {
        return false;
    }

    item->owner = owner;
    return true;
}

void *ListItemGetOwner(const ListItem_t *item)
{
    return item != NULL ? item->owner : NULL;
}

List_t *ListItemGetContainer(const ListItem_t *item)
{
    return item != NULL ? item->container : NULL;
}

bool ListItemIsLinked(const ListItem_t *item)
{
    return item != NULL && item->container != NULL &&
           item->next != NULL && item->previous != NULL;
}

bool ListInsertEnd(List_t *list, ListItem_t *newItem)
{
    if (!ListIsReady(list))
    {
        return false;
    }

    return ListLinkBefore(list, list->index, newItem);
}

bool ListPushFront(List_t *list, ListItem_t *newItem)
{
    if (!ListIsReady(list))
    {
        return false;
    }

    return ListLinkBefore(list, list->ListEnd.next, newItem);
}

bool ListPushBack(List_t *list, ListItem_t *newItem)
{
    if (!ListIsReady(list))
    {
        return false;
    }

    return ListLinkBefore(list, &list->ListEnd, newItem);
}

bool ListInsert(List_t *list, ListItem_t *newItem)
{
    if (!ListIsReady(list) || !ListItemIsDetached(newItem) || list->numOfItems == UINT32_MAX)
    {
        return false;
    }

    ListItem_t *position = list->ListEnd.next;

    /* The sentinel is tested by address, so UINT32_MAX is a valid item value.
     * Advance past equal keys to preserve their insertion order.
     */
    while (position != &list->ListEnd && position->itemValue <= newItem->itemValue)
    {
        position = position->next;
    }

    return ListLinkBefore(list, position, newItem);
}

bool ListInsertBefore(List_t *list, ListItem_t *reference, ListItem_t *newItem)
{
    if (!ListContains(list, reference))
    {
        return false;
    }

    return ListLinkBefore(list, reference, newItem);
}

bool ListInsertAfter(List_t *list, ListItem_t *reference, ListItem_t *newItem)
{
    if (!ListContains(list, reference))
    {
        return false;
    }

    return ListLinkBefore(list, reference->next, newItem);
}

bool ListRemove(ListItem_t *item)
{
    if (!ListItemIsLinked(item))
    {
        return false;
    }

    List_t *list = item->container;

    if (!ListIsReady(list) || item == &list->ListEnd || list->numOfItems == 0 || item->previous->next != item || item->next->previous != item)
    {
        return false;
    }

    item->previous->next = item->next;
    item->next->previous = item->previous;

    /* Retain the round-robin position when the current item is removed. */
    if (list->index == item)
    {
        list->index = item->previous;
    }

    item->container = NULL;
    item->next = NULL;
    item->previous = NULL;
    list->numOfItems--;

    return true;
}

ListItem_t *ListPopFront(List_t *list)
{
    ListItem_t *item = ListGetHead(list);
    return ListRemove(item) ? item : NULL;
}

ListItem_t *ListPopBack(List_t *list)
{
    ListItem_t *item = ListGetTail(list);
    return ListRemove(item) ? item : NULL;
}

uint32_t ListClear(List_t *list)
{
    uint32_t removed = 0;

    while (ListPopFront(list) != NULL)
    {
        removed++;
    }

    return removed;
}

bool ListIsEmpty(const List_t *list)
{
    return ListIsReady(list) && list->numOfItems == 0;
}

uint32_t ListGetSize(const List_t *list)
{
    return ListIsReady(list) ? list->numOfItems : 0;
}

bool ListContains(const List_t *list, const ListItem_t *item)
{
    return ListIsReady(list) && list->numOfItems != 0 &&
           ListItemIsLinked(item) && item != &list->ListEnd &&
           item->container == list;
}

ListItem_t *ListGetHead(const List_t *list)
{
    if (!ListIsReady(list) || list->numOfItems == 0)
    {
        return NULL;
    }

    return list->ListEnd.next;
}

ListItem_t *ListGetTail(const List_t *list)
{
    if (!ListIsReady(list) || list->numOfItems == 0)
    {
        return NULL;
    }

    return list->ListEnd.previous;
}

ListItem_t *ListFindByValue(const List_t *list, uint32_t value)
{
    for (ListItem_t *item = ListGetHead(list);
         item != NULL;
         item = ListGetNext(item))
    {
        if (item->itemValue == value)
        {
            return item;
        }
    }

    return NULL;
}

ListItem_t *ListFindByOwner(const List_t *list, const void *owner)
{
    for (ListItem_t *item = ListGetHead(list);
         item != NULL;
         item = ListGetNext(item))
    {
        if (item->owner == owner)
        {
            return item;
        }
    }

    return NULL;
}

ListItem_t *ListGetNext(const ListItem_t *item)
{
    if (!ListItemIsLinked(item) || item->next == &item->container->ListEnd)
    {
        return NULL;
    }

    return item->next;
}

ListItem_t *ListGetPrevious(const ListItem_t *item)
{
    if (!ListItemIsLinked(item) || item->previous == &item->container->ListEnd)
    {
        return NULL;
    }

    return item->previous;
}

void ListResetIndex(List_t *list)
{
    if (ListIsReady(list))
    {
        list->index = &list->ListEnd;
    }
}

ListItem_t *ListGetNextItem(List_t *list)
{
    if (!ListIsReady(list) || list->numOfItems == 0)
    {
        return NULL;
    }

    list->index = list->index->next;

    if (list->index == &list->ListEnd)
    {
        list->index = list->index->next;
    }

    return list->index;
}

void *ListGetNextOwner(List_t *list)
{
    return ListItemGetOwner(ListGetNextItem(list));
}

bool ListValidate(const List_t *list)
{
    if (!ListIsReady(list))
    {
        return false;
    }

    const ListItem_t *end = &list->ListEnd;
    const ListItem_t *previous = end;
    const ListItem_t *item = end->next;
    bool indexFound = (list->index == end);
    uint32_t count = 0;

    /* A count bound also detects a cycle that never returns to the sentinel. */
    while (item != end)
    {
        if (item == NULL || count == list->numOfItems ||
            item->container != list || item->previous != previous ||
            previous->next != item || item->next == NULL)
        {
            return false;
        }

        if (item == list->index)
        {
            indexFound = true;
        }

        previous = item;
        item = item->next;
        count++;
    }

    return count == list->numOfItems && indexFound &&
           end->previous == previous && previous->next == end;
}

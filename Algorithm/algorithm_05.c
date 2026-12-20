//
// Created by Fan on 2026/12/13.
//

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#include "algorithm_05.h"

static Single_List s_list;
static Double_List d_list;


static void SingleListInit(Single_List *list)
{
    list->item = NULL;
    list->end_item = NULL;
    list->item_num = 0;
}

static bool SingleListHeadInsert(Single_List *list, Single_Node *new_item)
{
    if(list == NULL || new_item == NULL)
    {
        printf("param error\r\n");
        return false;
    }
    /* Default: new node is tail, next must be NULL */
    new_item->next = NULL;

    if(list->item_num == 0)
    {
        list->item = new_item;
        list->end_item = new_item;
    }
    else
    {
        new_item->next = list->item;
        list->item = new_item;
    }

    list->item_num ++;
    return true;
}


static bool SingleListTailInsert(Single_List *list, Single_Node *new_item)
{
    if(list == NULL || new_item == NULL)
    {
        printf("param error\r\n");
        return false;
    }

    new_item->next = NULL;

    if(list->item_num == 0)
    {
        list->item = new_item;
        list->end_item = new_item;
    }
    else
    {
        list->end_item->next = new_item;
        list->end_item = new_item;
    }

    list->item_num ++;
    return true;
}

static bool SingleListRemoveItem(Single_List *list, Single_Node *item)
{
    if(list == NULL || item == NULL)
    {
        printf("param error\r\n");
        return false;
    }
    Single_Node *PreviousItem = NULL;
    Single_Node **Link = &(list->item);

    while(*Link != NULL && *Link != item)
    {
        PreviousItem = *Link;
        Link = &((*Link)->next);
    }

    if(*Link == NULL)
    {
        return false;
    }

    *Link = item->next;

    if(list->end_item == item)
    {
        list->end_item = PreviousItem;
    }

    list->item_num --;
    item->next = NULL;
    return true;
}


static void SingleListTraverse(Single_List *list)
{
    if(list == NULL)
    {
        return;
    }
    uint16_t index = 0;

    Single_Node *item = list->item;
    while (item != NULL)
    {
        index++;
        printf("index[%d] = %u\r\n",index, item->value);
        item = item->next;
    }
}

static bool SingleListReverse(Single_List *list)
{
    if(list == NULL)
    {
        return false;
    }

    if(list->item == NULL || list->item == list->end_item)
    {
        return true;
    }

    Single_Node *current_item = list->item;
    Single_Node *previous_item = NULL;
    Single_Node *old_head_item = list->item;
    Single_Node *old_tail_item = list->end_item;

    while (current_item != NULL)
    {
        Single_Node *next_item = current_item->next;
        current_item->next = previous_item;
        previous_item = current_item;
        current_item = next_item;
    }

    list->item = old_tail_item;
    list->end_item = old_head_item;
    list->end_item->next = NULL;

    return true;
}

static uint16_t SingleListGetListLen(Single_List *list)
{
    return list->item_num;
}

static void SingleListTest(void)
{
    Single_Node S_Node_00 = {0x00, NULL};
    Single_Node S_Node_01 = {0x01, NULL};
    Single_Node S_Node_02 = {0x02, NULL};
    Single_Node S_Node_03 = {0x03, NULL};
    Single_Node S_Node_04 = {0x04, NULL};
    Single_Node S_Node_05 = {0x05, NULL};
    Single_Node S_Node_10 = {0x06, NULL};
    Single_Node S_Node_11 = {0x07, NULL};
    Single_Node S_Node_12 = {0x08, NULL};
    Single_Node S_Node_13 = {0x09, NULL};
    Single_Node S_Node_14 = {0x0A, NULL};
    Single_Node S_Node_15 = {0x0B, NULL};

    SingleListInit(&s_list);

    SingleListHeadInsert(&s_list, &S_Node_00);
    SingleListHeadInsert(&s_list, &S_Node_01);
    SingleListHeadInsert(&s_list, &S_Node_02);
    SingleListHeadInsert(&s_list, &S_Node_03);
    SingleListHeadInsert(&s_list, &S_Node_04);
    SingleListHeadInsert(&s_list, &S_Node_05);
    SingleListTailInsert(&s_list, &S_Node_10);
    SingleListTailInsert(&s_list, &S_Node_11);
    SingleListTailInsert(&s_list, &S_Node_12);
    SingleListTailInsert(&s_list, &S_Node_13);
    SingleListTailInsert(&s_list, &S_Node_14);
    SingleListTailInsert(&s_list, &S_Node_15);

    SingleListTraverse(&s_list);

    SingleListReverse(&s_list);
    SingleListTraverse(&s_list);
    printf("Single List len = %d\r\n", SingleListGetListLen(&s_list));

    SingleListRemoveItem(&s_list, &S_Node_00);
    SingleListRemoveItem(&s_list, &S_Node_05);
    SingleListRemoveItem(&s_list, &S_Node_15);

    SingleListTraverse(&s_list);
    printf("Single List len = %d\r\n", SingleListGetListLen(&s_list));

    Single_Node not_in_list = {0xFF, NULL};
    if (!SingleListRemoveItem(&s_list, &not_in_list))
    {
        printf("remove not found: PASS\r\n");
    }
    SingleListTraverse(&s_list);  // 链表应保持不变
}

void DoubleListInit(Double_List *list)
{
    if(list == NULL)
    {
        return;
    }

    list->item_num = 0;
    list->item = NULL;
    list->end_item = NULL;
}

static bool DoubleListHeadInsert(Double_List *list, Double_Node *new_item)
{
    if(list == NULL || new_item == NULL)
    {
        return false;
    }

    if (list->item_num == UINT16_MAX)
    {
        printf("list is full\r\n");
        return false;
    }

    new_item->prev_item = NULL;
    new_item->next_item = list->item;

    if(list->item != NULL)
    {
        list->item->prev_item = new_item;
    }
    else
    {
        list->end_item = new_item;
    }

    list->item = new_item;
    list->item_num ++;
    return true;
}

static bool DoubleListTailInsert(Double_List *list, Double_Node *new_item)
{
    if(list == NULL || new_item == NULL)
    {
        return false;
    }

    if (list->item_num == UINT16_MAX)
    {
        printf("list is full\r\n");
        return false;
    }

    new_item->next_item = NULL;

    if(list->item_num == 0)
    {
        new_item->prev_item = NULL;
        list->item = new_item;
        list->end_item = new_item;
    }
    else
    {
        new_item->prev_item = list->end_item;
        list->end_item->next_item = new_item;
        list->end_item = new_item;
    }

    list->item_num ++;
    return true;
}

static bool DoubleListRemoveItem(Double_List *list, Double_Node *item)
{
    if(list == NULL || item == NULL)
    {
        return false;
    }

    if (list->item_num == 0)
    {
        printf("list is empty\r\n");
        return false;
    }

    if(list->item_num == 1)
    {
        list->item = NULL;
        list->end_item = NULL;
    }
    else
    {
        if(item->prev_item == NULL)
        {
            list->item = item->next_item;
            list->item->prev_item = NULL;
        }
        else if(item->next_item == NULL)
        {
            list->end_item = item->prev_item;
            item->prev_item->next_item = NULL;
        }
        else
        {
            item->prev_item->next_item = item->next_item;
            item->next_item->prev_item = item->prev_item;
        }
    }

    item->prev_item = NULL;
    item->next_item = NULL;

    list->item_num --;
    return true;
}

static void DoubleListTraverse(Double_List *list)
{
    if(list == NULL)
    {
        return;
    }
    uint16_t index = 0;

    Double_Node *item = list->item;
    while (item != NULL)
    {
        index++;
        printf("index[%d] = %u\r\n",index, item->value);
        item = item->next_item;
    }
}

static bool DoubleListReverse(Double_List *list)
{
    if(list == NULL)
    {
        return false;
    }

    if(list->item == NULL || list->item == list->end_item)
    {
        return true;
    }

    Double_Node *current_item = list->item;

    while (current_item != NULL)
    {
        Double_Node *temp_item = current_item->prev_item;
        current_item->prev_item = current_item->next_item;
        current_item->next_item = temp_item;

        current_item = current_item->prev_item;
    }

    Double_Node *old_head_item = list->item;
    list->item = list->end_item;
    list->end_item = old_head_item;

    return true;
}

static uint16_t DoubleListGetListLen(Double_List *list)
{
    return list->item_num;
}

static void DoubleListTest(void)
{
    Double_Node D_Node_00 = {0x00, NULL, NULL};
    Double_Node D_Node_01 = {0x01, NULL, NULL};
    Double_Node D_Node_02 = {0x02, NULL, NULL};
    Double_Node D_Node_03 = {0x03, NULL, NULL};
    Double_Node D_Node_04 = {0x04, NULL, NULL};
    Double_Node D_Node_05 = {0x05, NULL, NULL};
    Double_Node D_Node_10 = {0x06, NULL, NULL};
    Double_Node D_Node_11 = {0x07, NULL, NULL};
    Double_Node D_Node_12 = {0x08, NULL, NULL};
    Double_Node D_Node_13 = {0x09, NULL, NULL};
    Double_Node D_Node_14 = {0x0A, NULL, NULL};
    Double_Node D_Node_15 = {0x0B, NULL, NULL};

    DoubleListInit(&d_list);

    DoubleListHeadInsert(&d_list, &D_Node_00);
    DoubleListHeadInsert(&d_list, &D_Node_01);
    DoubleListHeadInsert(&d_list, &D_Node_02);
    DoubleListHeadInsert(&d_list, &D_Node_03);
    DoubleListHeadInsert(&d_list, &D_Node_04);
    DoubleListHeadInsert(&d_list, &D_Node_05);
    DoubleListTailInsert(&d_list, &D_Node_10);
    DoubleListTailInsert(&d_list, &D_Node_11);
    DoubleListTailInsert(&d_list, &D_Node_12);
    DoubleListTailInsert(&d_list, &D_Node_13);
    DoubleListTailInsert(&d_list, &D_Node_14);
    DoubleListTailInsert(&d_list, &D_Node_15);

    DoubleListTraverse(&d_list);

    DoubleListReverse(&d_list);
    DoubleListTraverse(&d_list);
    printf("Double List len = %d\r\n", DoubleListGetListLen(&d_list));

    DoubleListRemoveItem(&d_list, &D_Node_00);
    DoubleListRemoveItem(&d_list, &D_Node_05);
    DoubleListRemoveItem(&d_list, &D_Node_15);

    DoubleListTraverse(&d_list);
    printf("Double List len = %d\r\n", DoubleListGetListLen(&d_list));
}

void algorithm_05_test(void)
{
    SingleListTest();
    DoubleListTest();
}


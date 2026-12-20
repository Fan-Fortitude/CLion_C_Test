//
// Created by Fan on 2026/12/20.
//

// 合并两个有序链表

#include <stdio.h>

#include "algorithm_05.h"
#include "List/list.h"


void algorithm_06_test(void)
{
    List_t List_01 = {0};
    List_t List_02 = {0};
    List_t List_03 = {0};
    ListItem_t item[10] = {0};

    ListInitialise(&List_01);
    ListInitialise(&List_02);
    ListInitialise(&List_03);

    for(size_t i = 0; i < sizeof(item) / sizeof(item[0]); i++)
    {
        ListItemInitialise(&item[i]);
    }
    for(size_t i = 0; i < sizeof(item) / sizeof(item[0]); i++)
    {
        ListItemSetValue(&item[i], i);
    }

    ListInsert(&List_01, &item[0]);
    ListInsert(&List_01, &item[2]);
    ListInsert(&List_01, &item[4]);
    ListInsert(&List_01, &item[6]);
    ListInsert(&List_01, &item[8]);
    ListItem_t *tempItem_01 = List_01.ListEnd.next;
    while(tempItem_01 != &(List_01.ListEnd))
    {
        printf("list 01 item value = %u\r\n", tempItem_01->itemValue);
        tempItem_01 = tempItem_01->next;
    }

    ListInsert(&List_02, &item[1]);
    ListInsert(&List_02, &item[3]);
    ListInsert(&List_02, &item[5]);
    ListInsert(&List_02, &item[7]);
    ListInsert(&List_02, &item[9]);
    ListItem_t *tempItem_02 = List_02.ListEnd.next;
    while(tempItem_02 != &(List_02.ListEnd))
    {
        printf("list 02 item value = %u\r\n", tempItem_02->itemValue);
        tempItem_02 = tempItem_02->next;
    }

    tempItem_01 = List_01.ListEnd.next;
    tempItem_02 = List_02.ListEnd.next;
    while(tempItem_01 != &(List_01.ListEnd) && tempItem_02 != &(List_02.ListEnd))
    {
        ListItem_t   *tempItem_03 = NULL;
        if(tempItem_01->itemValue <= tempItem_02->itemValue)
        {
            tempItem_03 = tempItem_01;
            tempItem_01 = tempItem_01->next;
        }
        else
        {
            tempItem_03 = tempItem_02;
            tempItem_02 = tempItem_02->next;
        }
        ListRemove(tempItem_03);
        ListInsert(&List_03, tempItem_03);
    }

    while (tempItem_01 != &(List_01.ListEnd) && tempItem_01 != NULL)
    {
        ListItem_t *next = tempItem_01->next;

        ListRemove(tempItem_01);
        ListInsert(&List_03, tempItem_01);

        tempItem_01 = next;
    }

    while (tempItem_02 != &(List_02.ListEnd) && tempItem_02 != NULL)
    {
        ListItem_t *next = tempItem_02->next;

        ListRemove(tempItem_02);
        ListInsert(&List_03, tempItem_02);

        tempItem_02 = next;
    }

    ListItem_t *tempItem_03 = List_03.ListEnd.next;
    while(tempItem_03 != &(List_03.ListEnd))
    {
        printf("list 03 item value = %u\r\n", tempItem_03->itemValue);
        tempItem_03 = tempItem_03->next;
    }
}


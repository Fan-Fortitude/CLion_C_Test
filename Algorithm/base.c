//
// Created by Fan on 2026/12/12.
//

#include <time.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "base.h"

void showArrData(uint8_t *arr, int8_t len)
{
    if(arr == NULL || len == 0)
    {
        return;
    }

    for(int8_t i = 0; i < len; i++)
    {
        printf("%u ", arr[i]);
    }

    printf("\r\n");
}

void createRandArr(uint8_t *arr, uint16_t len)
{
    if (arr == NULL || len == 0)
    {
        printf("create Rand Arr error\r\n");
        return;
    }

    for (uint16_t i = 0; i < len; i++)
    {
        arr[i] = (uint8_t)((rand() % 100) + 1);   // 1 ~ 100
    }
}

/*
 * 生成乱序数组，且任意相邻元素不相同。
 * 说明：
 *   - 数值范围 1 ~ 100
 *   - len >= 3 时保证既非严格递增也非严格递减
 *   - len < 3 时仅保证相邻不同（两元素必然一增一减，无法定义“乱序”）
 */
void createRandAdjacentDiffArr(uint8_t *arr, uint16_t len)
{
    if (arr == NULL || len == 0)
    {
        printf("create Rand Adjacent Diff Arr error\r\n");
        return;
    }

    /* 1. Generate random values with adjacent elements different */
    arr[0] = (uint8_t)((rand() % 100) + 1);
    for (uint16_t i = 1; i < len; i++)
    {
        uint8_t v;
        do
        {
            v = (uint8_t)((rand() % 100) + 1);
        } while (v == arr[i - 1]);
        arr[i] = v;
    }

    if (len < 3)
    {
        return;
    }

    /* 2. Check strict monotonic; if so, break it */
    bool inc = true;
    bool dec = true;
    for (uint16_t i = 1; i < len; i++)
    {
        if (arr[i] <= arr[i - 1]) inc = false;
        if (arr[i] >= arr[i - 1]) dec = false;
    }

    if (inc || dec)
    {
        /*
         * Swap arr[0] and arr[1].
         * - Adjacent different is preserved:
         *   original arr[0] != arr[1], and after swap
         *   new arr[1] (=old arr[0]) != arr[2] because the
         *   original array was strictly monotonic.
         * - Strict monotonic is broken:
         *   new arr[0] and new arr[1] now have opposite order.
         */
        uint8_t t = arr[0];
        arr[0] = arr[1];
        arr[1] = t;
    }
}


/* 增序比较：小的在前 */
static int cmpU8Asc(const void *a, const void *b)
{
    uint8_t va = *(const uint8_t *)a;
    uint8_t vb = *(const uint8_t *)b;
    return (va > vb) - (va < vb);
}

/* 降序比较：大的在前 */
static int cmpU8Desc(const void *a, const void *b)
{
    uint8_t va = *(const uint8_t *)a;
    uint8_t vb = *(const uint8_t *)b;
    return (vb > va) - (vb < va);
}

/*
 * 生成随机有序数组
 * arr       : 目标数组
 * len       : 元素个数
 * ascending : true 增序，false 降序
 */
void createRandSortedArr(uint8_t *arr, uint16_t len, bool ascending)
{
    if (arr == NULL || len == 0)
    {
        printf("create Rand Sorted Arr error\r\n");
        return;
    }

    /* 1. 先随机填数，范围 1 ~ 100 */
    for (uint16_t i = 0; i < len; i++)
    {
        arr[i] = (uint8_t)((rand() % 100) + 1);
    }

    /* 2. 按方向排序 */
    qsort(arr, len, sizeof(uint8_t), ascending ? cmpU8Asc : cmpU8Desc);
}


//
// Created by Fan on 2026/12/12.
//

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "base/base.h"
#include "algorithm_04.h"

/*
 * 在升序数组 arr[0..len-1] 中查找
 * 第一个大于 target 的元素下标。
 * 返回值范围 [0, len]：
 *   < len : 找到了，返回该下标
 * == len : 不存在大于 target 的元素
 */
int16_t findFirstGreaterIndex(uint8_t *arr, int16_t len, uint8_t target)
{
    if (arr == NULL || len == 0)
    {
        return 0;
    }

    int16_t left = 0;
    int16_t right = len -1;

    while(left < right)
    {
        int16_t middle = left + (right-left)/2;

        if(arr[middle] <= target)
        {
            left = middle + 1;
        }
        else
        {
            right = middle;
        }
    }

    return left;
}

/*
 * 在升序数组 arr[0..len-1] 中查找
 * 第一个小于 target 的元素下标。
 * 返回值范围 [0, len]：
 *   < len : 找到了，返回该下标
 * == len : 不存在大于 target 的元素
 */
int16_t findFirstLessIndex(uint8_t *arr, int16_t len, uint8_t target)
{
    if (arr == NULL || len == 0)
    {
        return 0;
    }

    int16_t left = 0;
    int16_t right = len -1;

    while(left < right)
    {
        int16_t middle = left + (right-left)/2;

        if(arr[middle] < target)
        {
            left = middle;
        }
        else
        {
            right = middle - 1;
        }
    }

    return left;
}


/*
 * 在乱序数组（任意相邻两个元素之间都不相同） arr[0..len-1] 中查找
 * 任意一个峰值元素。
 * 返回值范围 [0, len]：
 *   < len : 找到了，返回该下标
 * == len : 不存在大于 target 的元素
 */
int16_t findFirstPeakIndex(uint8_t *arr, int16_t len)
{
    if (arr == NULL || len == 0)
    {
        return -1;
    }
    
    if(len == 1)
    {
        return 0;
    }
    
    if(arr[0] > arr[1])
    {
        return 1;
    }

    if(arr[len-2] < arr[len-1])
    {
        return len-1;
    }
 
    int16_t left = 0;
    int16_t right = len -1;

    while(left < right)
    {
        int16_t middle = left + (right-left)/2;

        if(arr[middle] < arr[middle + 1])
        {
            left = middle + 1;
        }
        else
        {
            right = middle;
        }
    }

    return left;
}


void algorithm_04_test(void)
{
    uint8_t target = 68;
    uint8_t arr_1[10] = {0};
    uint8_t arr_2[10] = {0};

    createRandSortedArr(arr_1, sizeof(arr_1) / sizeof(arr_1[0]), true);
    showArrData(arr_1, sizeof(arr_1) / sizeof(arr_1[0]));

    int16_t idx1 = findFirstGreaterIndex(arr_1, sizeof(arr_1) / sizeof(arr_1[0]), target);

    if (idx1 < sizeof(arr_1) / sizeof(arr_1[0]))
    {
        printf("First greater than %u: arr_1[%u] = %u\r\n", target, idx1, arr_1[idx1]);
    }
    else
    {
        printf("No element greater than %u\r\n", target);
    }

    int16_t idx2 = findFirstLessIndex(arr_1, sizeof(arr_1) / sizeof(arr_1[0]), target);

    if (idx2 < sizeof(arr_1) / sizeof(arr_1[0]))
    {
        printf("First less than %u: arr_1[%u] = %u\r\n", target, idx2, arr_1[idx2]);
    }
    else
    {
        printf("No element less than %u\r\n", target);
    }


    createRandAdjacentDiffArr(arr_2, sizeof(arr_2)/ sizeof (uint8_t));
    showArrData(arr_2, sizeof(arr_2) / sizeof(arr_2[0]));
    int16_t idx3 = findFirstPeakIndex(arr_2, sizeof(arr_2) / sizeof(arr_2[0]));

    if (idx3 < sizeof(arr_2) / sizeof(arr_2[0]))
    {
        printf("Peak value arr[%u] = %u\r\n", idx3, arr_2[idx3]);
    }
    else
    {
        printf("No element is peak %u\r\n", target);
    }
}




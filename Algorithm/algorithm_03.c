//
// Created by Fan on 2026/12/12.
//

#include <stdint.h>

#include "base/base.h"
#include "algorithm_03.h"

static void arrSwap(uint8_t *arr, int8_t index1, int8_t index2)
{
    if(arr == NULL || index1 == index2)
    {
        return;
    }

    uint8_t temp = arr[index2];
    arr[index2] = arr[index1];
    arr[index1] = temp;
}

static void insertionSort(uint8_t *arr, int8_t len)
{
    if(arr == NULL || len < 2)
    {
        return;
    }

    for(int8_t i = 1;  i < len; i++)
    {
        for(int8_t j = i - 1; j >= 0 && arr[j] > arr[j+1]; j--)
        {
            arrSwap(arr, j, j+1);
        }
    }
}


static void bubbleSort(uint8_t *arr, int8_t len)
{
    if(arr == NULL || len < 2)
    {
        return;
    }

    for(int8_t i = len -1; i > 0; i--)
    {
        for(int8_t j = 0; j < i; j++)
        {
            if(arr[j] > arr[j+1])
            {
                arrSwap(arr, j, j+1);
            }
        }
    }
}


static void selectSort(uint8_t *arr, int8_t len)
{
    if(arr == NULL || len < 2)
    {
        return;
    }

    for(int8_t i = 0; i < len; i++)
    {
        uint8_t minIndex = i;
        for(int8_t j = i+1; j < len; j++)
        {
            if(arr[j] < arr[minIndex])
            {
                minIndex = j;
            }
        }
        arrSwap(arr, i, minIndex);
    }
}



void algorithm_03_test(void)
{
    uint8_t arr1[] = {5, 4, 2, 3,1};
    insertionSort(arr1, sizeof(arr1));
    showArrData(arr1, sizeof(arr1));

    uint8_t arr2[] = {5, 4, 2, 3,1};
    bubbleSort(arr2, sizeof(arr2));
    showArrData(arr2, sizeof(arr2));

    uint8_t arr3[] = {5, 4, 2, 3,1};
    selectSort(arr3, sizeof(arr3));
    showArrData(arr3, sizeof(arr3));
}
//
// Created by Fan on 2026/12/12.
//


#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#include "algorithm_02.h"

//如果有100个人，每个人在最开始都有100元钱。
//现在要开始一个游戏，每轮游戏中，每个人需要将自己的一块钱给任意的其他任。
//如果某个人没钱了，那么他就不不能再给其他人钱了，但是可以接受其他人的钱。

//重复多次后，计算这100个人所在社会的Gini系数

/* person :原始数据
 * count: 交换次数
*/
bool exchangeMoney(uint32_t * person, uint32_t count)
{
    if(person == NULL || count == 0)
    {
        printf("param error\r\n");
        return false;
    }

    for(uint32_t play_index = 0; play_index < count; play_index++)
    {
        for(uint8_t index = 0; index < 100; index++)
        {
            if(person[index] > 0)
            {
                uint8_t targePerson = 0;
                do {
                    // 生成 [0, 99] 的整数
                    targePerson = rand() % 100;
                }while(targePerson == index);

                person[index] --;
                person[targePerson] ++;
            }
            else
            {
                continue;
            }
        }
    }

    return true;
}

double calculateGini(uint32_t * person, uint32_t personCount)
{
    double sumOfWealth = 0.0;
    double sumOfAbsoluteDifferences = 0.0;

    for(uint32_t i = 0; i < personCount; i++)
    {
        sumOfWealth += person[i];
        for(uint32_t j = 0; j < personCount; j++)
        {
            sumOfAbsoluteDifferences += abs(person[i] - person[j]);
        }
    }

    return sumOfAbsoluteDifferences / (2*personCount*sumOfWealth);
}


void algorithm_02_test(void)
{
    uint32_t  PersonMoney[100] = {0};
    for (uint8_t person = 0; person < 100; person++)
    {
        PersonMoney[person] = 100;
    }

    exchangeMoney(PersonMoney, 10000);
    printf("Gini  = %f\r\n", calculateGini(PersonMoney, 100));
}

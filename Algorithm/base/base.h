//
// Created by Fan on 2026/12/12.
//

#ifndef C_TEST_BASE_H
#define C_TEST_BASE_H

#include <stdint.h>
#include <stdbool.h>

void showArrData(uint8_t *arr, int8_t len);
void createRandArr(uint8_t *arr, uint16_t len);
void createRandAdjacentDiffArr(uint8_t *arr, uint16_t len);
void createRandSortedArr(uint8_t *arr, uint16_t len, bool ascending);

#endif //C_TEST_BASE_H

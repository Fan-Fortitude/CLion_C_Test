#ifndef __CRC_CHECK_H
#define __CRC_CHECK_H

#include <stdint.h>


#define CRC_CHECK_16


#ifdef CRC_CHECK_8

/**
 * @brief  计算并追加 CRC8 校验码
 * @param  ptr  指向数据缓冲区的指针
 * @param  len  数据长度（单位：字节）
 */
uint8_t crc8_calculate(const uint8_t *data, uint16_t len);

/**
 * @brief  校验 CRC8 校验码
 * @param  ptr  指向数据缓冲区的指针
 * @param  len  数据长度（单位：字节）
 */
uint8_t crc8_check(const uint8_t *data, uint16_t len);

#endif // !CRC_CHECK_8


#ifdef CRC_CHECK_16

// 结构体：将 16 位 CRC 拆分为高低字节
typedef union
{
    uint16_t word;
    struct
    {
        uint8_t low;
        uint8_t high;
    } byte;
} CRC_RESULT_T;

/**
 * @brief  计算 CRC16 校验码（不修改输入数据）
 * @param  ptr  指向数据缓冲区的指针
 * @param  len  数据长度（单位：字节）
 * @return 计算出的 CRC16 值
 */
CRC_RESULT_T crc16_calculate(const uint8_t *ptr, uint16_t len);

/**
 * @brief  校验数据的 CRC16 是否正确
 * @param  ptr  指向数据缓冲区的指针（包含 CRC 校验码）
 * @param  len  数据长度（不含 CRC 的原始数据长度）
 * @return 1（校验成功），0（校验失败）
 */
uint8_t crc16_str_rece(uint8_t *ptr, uint16_t len);

#endif // !CRC_CHECK_16



#endif // !__CRC_CHECK_

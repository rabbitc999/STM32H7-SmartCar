/*
 * tool.h
 *
 *  Created on: 2026年5月5日
 *      Author: rabbitc
 */

#ifndef USER_TOOL_H_
#define USER_TOOL_H_

/**
 * @brief 读取 u16。
 * @param ptr 输入参数。
 * @return 函数执行结果。
 */
uint16_t __read_u16(uint8_t* ptr);
/**
 * @brief 读取 u32。
 * @param ptr 输入参数。
 * @return 函数执行结果。
 */
uint32_t __read_u32(uint8_t* ptr);
/**
 * @brief 读取 float。
 * @param ptr 输入参数。
 * @return 函数执行结果。
 */
float __read_float(uint8_t* ptr);
/**
 * @brief memcpy。
 * @param dest 输入参数。
 * @param src 输入参数。
 * @param n 输入参数。
 * @return 函数执行结果。
 */
void* __memcpy(void* dest, const void* src, size_t n);

#endif /* USER_TOOL_H_ */

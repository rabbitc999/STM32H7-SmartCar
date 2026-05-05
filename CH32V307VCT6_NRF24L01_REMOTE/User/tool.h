/*
 * tool.h
 *
 *  Created on: 2026Äê5ÔÂ5ÈÕ
 *      Author: rabbitc
 */

#ifndef USER_TOOL_H_
#define USER_TOOL_H_

uint16_t __read_u16(uint8_t* ptr);
uint32_t __read_u32(uint8_t* ptr);
float __read_float(uint8_t* ptr);
void* __memcpy(void* dest, const void* src, size_t n);

#endif /* USER_TOOL_H_ */

/*
 * tool.c
 *
 *  Created on: 2026年5月5日
 *      Author: rabbitc
 */

#include <stddef.h>
#include <stdint.h>

/**
 * @brief memcpy。
 * @param dest 输入参数。
 * @param src 输入参数。
 * @param n 输入参数。
 * @return 函数执行结果。
 */
void* __memcpy(void* dest, const void* src, size_t n)
{
    if (dest == NULL || src == NULL || n == 0)
    {
        return dest;
    }

    unsigned char* p_dest = (unsigned char*)dest;
    const unsigned char* p_src = (const unsigned char*)src;

    // 判断是否存在内存重叠
    if (p_dest <= p_src || p_dest >= p_src + n)
    {

        // 1.1 处理前导未对齐字节
        while (((unsigned long)p_dest & 0x3) && n > 0)
        {
            *p_dest++ = *p_src++;
            n--;
        }

        // 1.2 4字节批量拷贝
        unsigned int* p_dest_word = (unsigned int*)p_dest;
        const unsigned int* p_src_word = (const unsigned int*)p_src;
        size_t word_count = n / 4;
        while (word_count--)
        {
            *p_dest_word++ = *p_src_word++;
        }

        // 1.3 处理尾部剩余字节
        p_dest = (unsigned char*)p_dest_word;
        p_src = (const unsigned char*)p_src_word;
        size_t remaining_bytes = n % 4;
        while (remaining_bytes--)
        {
            *p_dest++ = *p_src++;
        }

    }
    else
    {
        // 将指针直接移到内存块的最后一个字节
        p_dest = p_dest + n - 1;
        p_src = p_src + n - 1;

        // 2.1 处理尾部未对齐字节（从后往前对齐）
        // 只要目标地址没有4字节对齐，就先逐字节倒着拷贝
        while (((unsigned long)(p_dest + 1) & 0x3) && n > 0) {
            *p_dest-- = *p_src--;
            n--;
        }

        // 2.2 4字节批量拷贝（从后往前）
        // 注意：这里强转时要退回4个字节，指向当前对齐的最后一个完整word
        unsigned int* p_dest_word = (unsigned int*)(p_dest + 1) - 1;
        const unsigned int* p_src_word = (const unsigned int*)(p_src + 1) - 1;
        size_t word_count = n / 4;
        while (word_count--) {
            *p_dest_word-- = *p_src_word--;
        }

        // 2.3 处理头部剩余字节
        p_dest = (unsigned char*)p_dest_word;
        p_src = (const unsigned char*)p_src_word;
        size_t remaining_bytes = n % 4;
        while (remaining_bytes--) {
            *p_dest-- = *p_src--;
        }
    }

    return dest;
}

/**
 * @brief 读取 u16。
 * @param ptr 输入参数。
 * @return 函数执行结果。
 */
uint16_t __read_u16(uint8_t* ptr)
{
    return ptr[0] | (ptr[1] << 8);
}

/**
 * @brief 读取 u32。
 * @param ptr 输入参数。
 * @return 函数执行结果。
 */
uint32_t __read_u32(uint8_t* ptr)
{
    return __read_u16(&ptr[0]) | (__read_u16(&ptr[2]) << 16);
}

/**
 * @brief 读取 float。
 * @param ptr 输入参数。
 * @return 函数执行结果。
 */
float __read_float(uint8_t* ptr)
{
    uint32_t num = __read_u32(ptr);
    float result;
    __memcpy(&result, &num, sizeof(float));
    return result;
}

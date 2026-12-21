#ifndef __BSP_MEMORY_H
#define __BSP_MEMORY_H

#include <stdint.h>
#include <stdlib.h>

#include "bsp_malloc.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
  * @brief  MemorySource类型定义
  */
typedef enum __MemorySource_T
{
    MP_ROM_IN = 1,
    MP_RAM_EX = 2,
#if SRAM_BANK >= 2
    MP_RAM_IN = 3,
#else
    MP_RAM_IN = MP_RAM_EX,
#endif
} MemorySource_T;

/**
  * @brief  初始化内存池
  * @return 无返回值
  */
void Memory_Init(void);
/**
  * @brief  内存池分配内存
  * @param  select 内存池选择
  * @param  size 申请内存大小
  * @return 无返回值
  */
void *Memory_Malloc(MemorySource_T select, size_t size);
/**
  * @brief  内存池释放内存
  * @param  select 内存池选择
  * @param  ptr 释放的内存指针
  * @return 无返回值
  */
void Memory_Free(MemorySource_T select, void *ptr);
/**
  * @brief  内存池重新分配内存
  * @param  select 内存池选择
  * @param  ptr 需要重新分配的内存指针
  * @param  newSize 新的内存大小
  * @return 无返回值
  */
void *Memory_Realloc(MemorySource_T select, void *ptr, size_t newSize);
/**
  * @brief  获取内存池信息
  * @param  select 内存池选择
  * @param  total 总内存  (KB)
  * @param  used 已用内存  (KB)
  * @return 无返回值
  */
void Memory_GetInfo(MemorySource_T select, float *total, float *used);

/**
  * @brief  分配并复制字符串（安全版）
  * @param  select 内存池选择
  * @param  src 源字符串指针
  * @param  max_len 最大复制长度（防止越界访问）
  * @return 返回分配到的内存地址，失败返回空指针
  */
char *String_MallocCopy(MemorySource_T select, const char *src, uint32_t max_len);
/**
  * @brief  安全字符串拷贝函数
  * @param  dst 目标缓冲区指针
  * @param  src 源字符串指针
  * @param  max_len 最大拷贝长度（目标缓冲区总大小，包含结尾的'\0'）
  * @return 返回处理结果
  */
uint32_t String_Copy(char *dst, const char *src, uint32_t max_len);
/**
  * @brief  获取字符串长度（带最大长度限制）
  * @param  str 字符串指针
  * @param  max_len 最大搜索长度（防止越界访问）
  * @return 返回处理结果
  */
uint32_t String_GetLength(const char *str, uint32_t max_len);
/**
  * @brief  判断两个字符串是否相等
  * @param  str1 第一个字符串
  * @param  str2 第二个字符串
  * @param  max_len 最大比较长度
  * @return 返回处理结果
  */
uint32_t String_IsEqual(const char *str1, const char *str2, uint32_t max_len);
/**
  * @brief  比较两个字符串（字典序）
  * @param  str1 第一个字符串
  * @param  str2 第二个字符串
  * @param  max_len 最大比较长度
  * @return 返回处理结果
  */
int32_t String_Compare(const char *str1, const char *str2, uint32_t max_len);
/**
  * @brief  比较两个字符串（字典序，不区分大小写）
  * @param  str1 第一个字符串
  * @param  str2 第二个字符串
  * @param  max_len 最大比较长度
  * @return 返回处理结果
  */
int32_t String_CompareWithoutCase(const char *str1, const char *str2, uint32_t max_len);
/**
  * @brief  字符串连接（安全版）
  * @param  dst 目标字符串缓冲区
  * @param  src 源字符串
  * @param  max_len 目标缓冲区总大小（包含结尾的'\0'）
  * @return 返回处理结果
  */
uint32_t String_Concat(char *dst, const char *src, uint32_t max_len);
/**
  * @brief  判断子串是否为父串的子串（安全版，带长度限制）
  * @param  parent 父串指针
  * @param  sub 子串指针
  * @param  parent_max_len 父串最大长度
  * @param  sub_max_len 子串最大长度
  * @return 返回处理结果
  */
uint32_t String_IsSubstring(const char *parent, const char *sub, uint32_t parent_max_len, uint32_t sub_max_len);
/**
  * @brief  查找子串在父串中的位置（安全版，带长度限制）
  * @param  parent 父串指针
  * @param  sub 子串指针
  * @param  parent_max_len 父串最大长度
  * @param  sub_max_len 子串最大长度
  * @return 返回处理结果
  */
uint32_t String_FindSubstring(const char *parent, const char *sub, uint32_t parent_max_len, uint32_t sub_max_len);
/**
  * @brief  删除字符串前后的空白字符（原地修改）
  * @param  str 待处理的字符串指针
  * @param  max_len 最大处理长度（防止越界访问）
  * @return 返回处理结果
  */
uint32_t String_Trim(char *str, uint32_t max_len);
/**
  * @brief  字符串转换为大写（原地修改）
  * @param  str 待转换的字符串指针
  * @param  max_len 最大转换长度（防止越界访问）
  * @return 无返回值
  */
void String_ToUpperCase(char *str, uint32_t max_len);
/**
  * @brief  字符串转换为小写（原地修改）
  * @param  str 待转换的字符串指针
  * @param  max_len 最大转换长度（防止越界访问）
  * @return 无返回值
  */
void String_ToLowerCase(char *str, uint32_t max_len);
/**
  * @brief  BKDR哈希函数（区分大小写）
  * @param  str 输入字符串
  * @param  max_len 最大处理长度
  * @return 返回处理结果
  */
uint32_t String_HashKey(const char *str, uint32_t max_len);
/**
  * @brief  BKDR哈希函数（不区分大小写）
  * @param  str 输入字符串
  * @param  max_len 最大处理长度
  * @return 返回处理结果
  */
uint32_t String_HashKeyWithoutCase(const char *str, uint32_t max_len);
/**
  * @brief  判断两个字符串是否相等
  * @param  str1 第一个字符串
  * @param  str2 第二个字符串
  * @param  max_len 最大比较长度
  * @return 返回处理结果
  */
uint32_t String_IsEqual(const char *str1, const char *str2, uint32_t max_len);

/**
  * @brief  内存拷贝函数（优化：4字节对齐访问，处理重叠）
  * @param  dst 目标内存区域
  * @param  src 源内存区域
  * @param  size 拷贝大小（字节数）
  * @return 无返回值
  */
void Memory_Copy(void *dst, const void *src, size_t size);
/**
  * @brief  内存设置函数（优化：4字节对齐写入）
  * @param  dst 目标内存区域
  * @param  value 8位设置数值（低字节有效）
  * @param  size 设置大小（字节数）
  * @return 无返回值
  */
void Memory_Set(void *dst, uint8_t value, size_t size);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_MEMORY_H */
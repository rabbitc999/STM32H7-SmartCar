#ifndef __BSP_FIFO_H
#define __BSP_FIFO_H

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

/* FIFO操作状态码 */
#define FIFO_OK             0  /* 操作成功 */
#define FIFO_ERROR_FULL     1  /* FIFO已满错误 */
#define FIFO_ERROR_EMPTY    2  /* FIFO为空错误 */
#define FIFO_ERROR_SIZE     3  /* 大小错误（批量操作时空间不足） */
#define FIFO_ERROR_OTHER    3  /* 其他错误 */

/* FIFO查找状态码 */
#define FIFO_FIND           1
#define FIFO_NOT_FIND       0

/* 是否支持原子操作头文件 */
#define FIFO_ATOMIC_SUPPORT 1

/* 如果不支持原子操作，提供基本实现 */
#if defined(FIFO_ATOMIC_SUPPORT) && FIFO_ATOMIC_SUPPORT
#include <stdatomic.h>
#else
/* 简单的原子操作模拟（非线程安全，仅用于单线程环境） */
#define _Atomic                volatile
#define atomic_store(ptr, val) (*(ptr) = (val))
#define atomic_load(ptr)       (*(ptr))
#define atomic_compare_exchange_weak(ptr, expected, desired) \
    (*(ptr) == *(expected) ? (*(ptr) = (desired), 1) : (*(expected) = *(ptr), 0))
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief FIFO结构体定义
 *
 * 使用循环缓冲区实现的线程安全FIFO，支持多生产者和多消费者
 */
typedef struct __FIFO_T {
#if defined(FIFO_ATOMIC_SUPPORT) && FIFO_ATOMIC_SUPPORT
    _Atomic uint32_t start;  /* 起始位置指针（原子操作） */
    _Atomic uint32_t end;    /* 结束位置指针（原子操作） */
#else
    volatile uint32_t start;  /* 起始位置指针（原子操作） */
    volatile uint32_t end;    /* 结束位置指针（原子操作） */
#endif
    volatile uint32_t size;   /* 缓冲区总大小 */
    volatile uint32_t count;  /* 元素数量 */
    volatile uint32_t esize;  /* 每个元素的大小（字节） */
    volatile uint8_t *buffer; /* 数据缓冲区指针 */
} FIFO_T;

/**
  * @brief  初始化FIFO
  * @param  fifo FIFO结构体指针
  * @param  buffer 数据缓冲区指针
  * @param  elementSize 每个元素的大小（字节）
  * @param  elementCount 元素数量
  * @return 无返回值
  */
void FIFO_Init(FIFO_T *fifo, uint8_t *buffer, uint32_t elementSize, uint32_t elementCount);
/**
  * @brief  获取FIFO总大小
  * @param  fifo FIFO结构体指针
  * @return 返回处理结果
  */
uint32_t FIFO_GetCapacity(FIFO_T *fifo);
/**
  * @brief  获取FIFO中元素数量
  * @param  fifo FIFO结构体指针
  * @return 返回处理结果
  */
uint32_t FIFO_GetLength(FIFO_T *fifo);
/**
  * @brief  检查FIFO是否为空
  * @param  fifo FIFO结构体指针
  * @return 返回处理结果
  */
uint32_t FIFO_IsEmpty(FIFO_T *fifo);
/**
  * @brief  获取FIFO剩余空间
  * @param  fifo FIFO结构体指针
  * @return 返回处理结果
  */
uint32_t FIFO_GetRemain(FIFO_T *fifo);
/**
  * @brief  检查FIFO是否已满
  * @param  fifo FIFO结构体指针
  * @return 返回处理结果
  */
uint32_t FIFO_IsFull(FIFO_T *fifo);
/**
  * @brief  使用CAS操作向FIFO添加多个元素（批量操作）
  * @param  fifo FIFO结构体指针
  * @param  element 要添加的元素数组指针
  * @param  count 要添加的元素数量
  * @return 返回处理结果
  */
uint8_t FIFO_WriteBuffer(FIFO_T *fifo, void *element, uint32_t count);
/**
  * @brief  使用CAS操作从FIFO获取多个元素（批量操作）
  * @param  fifo FIFO结构体指针
  * @param  element 存储获取元素的数组指针(传入NULL不写入，仅移除元素)
  * @param  count 要获取的元素数量
  * @return 返回处理结果
  */
uint32_t FIFO_ReadBuffer(FIFO_T *fifo, void *element, uint32_t count);
/**
  * @brief  查看FIFO中的多个元素（不移除，不需要CAS）
  * @param  fifo FIFO结构体指针
  * @param  element 存储查看元素的数组指针
  * @param  index 起始索引
  * @param  count 要查看的元素数量
  * @return 返回处理结果
  */
uint32_t FIFO_GetBuffer(FIFO_T *fifo, void *element, uint32_t index, uint32_t count);
/**
  * @brief  移动FIFO中的多个元素（删除count个元素后再添加count个元素）
  * @param  fifo FIFO结构体指针
  * @param  element 存储移动的数组指针
  * @param  count 要移动的元素数量
  * @return 返回处理结果
  */
uint32_t FIFO_MoveBuffer(FIFO_T *fifo, void *element, uint32_t count);
/**
  * @brief  写入数据或移动元素（队列满时自动覆盖）
  * @param  fifo FIFO结构体指针
  * @param  element 要写入的元素数组指针
  * @param  count 要写入的元素数量
  * @return 返回处理结果
  */
uint32_t FIFO_WriteOrMove(FIFO_T *fifo, void *element, uint32_t count);
/**
  * @brief  查找FIFO中是否包含指定的字节序列 (原子操作版)
  * @param  FIFO FIFO结构体指针
  * @param  pattern 要查找的字节序列
  * @param  patternSize 字节序列长度
  * @return 返回处理结果
  */
uint32_t FIFO_IsContains(FIFO_T *FIFO, const void *pattern, uint32_t patternSize);
/**
  * @brief  清空FIFO
  * @param  fifo FIFO结构体指针
  * @return 无返回值
  */
void FIFO_Clear(FIFO_T *fifo);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_FIFO_H */

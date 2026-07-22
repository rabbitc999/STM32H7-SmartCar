#include <time.h>
#include "bsp_system.h"

/**
 * @brief 重分配内存
 * @param ptr 现有内存指针，如果为 NULL 则相当于 malloc
 * @param size 新的内存大小
 */
void *lua_realloc(void *ptr, uint32_t size)
{
    if (ptr == NULL)
    {
        return Memory_Malloc(MP_RAM_EX, size);
    }
    return Memory_Realloc(MP_RAM_EX, ptr, size);
}

/**
 * @brief 释放内存
 * @param ptr 要释放的内存指针
 */
void lua_free(void *ptr)
{
    Memory_Free(MP_RAM_EX, ptr);
}

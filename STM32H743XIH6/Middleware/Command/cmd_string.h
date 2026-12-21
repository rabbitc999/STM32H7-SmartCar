#ifndef __CMD_STRING_H
#define __CMD_STRING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <math.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 变量类型 */
/**
 * @brief  描述命令字符串变量Type的数据结构
 */
typedef enum __CmdStringVarType_T
{
    CMD_STR_VAR_NUMBER,
    CMD_STR_VAR_STRING
} CmdStringVarType_T;

/* 变量结构 */
/**
 * @brief  描述命令字符串变量的数据结构
 */
typedef struct __CmdStringVar_T
{
    char *string;
    volatile float floatNumber;
    volatile int32_t intNumber;
    volatile uint32_t unsignedNumber;
    CmdStringVarType_T type;
} CmdStringVar_T;

/* 变量数据包 */
/**
 * @brief  字符串命令解析后的参数包
 */
typedef struct __CmdStringDataPacket_T
{
    CmdStringVar_T *varList;
    uint16_t count;
} CmdStringDataPacket_T;

/* 命令函数类型 */
typedef uint16_t (*CmdStringFunc_T)(uint8_t comX, CmdStringDataPacket_T *packet);

/* 命令未找到回调函数指针类型 */
typedef uint16_t (*CmdStringNotFoundCallback_T)(uint8_t comX, const char *commandName, CmdStringDataPacket_T *packet);

/* 命令注册函数 */
/**
 * @brief  添加CMD字符串
 * @param  command command 字符串指针
 * @param  func 函数对象
 * @param  parameterCount parameterCount 整数参数
 * @param  helpString helpString 字符串指针
 * @return 返回状态码，0 表示成功
 */
int8_t CMD_StrAdd(const char *command, CmdStringFunc_T func, uint8_t parameterCount, const char *helpString);
/**
 * @brief  清空Up
 * @return 无返回值
 */
void CMD_StrClearUp(void);
/**
 * @brief  CMD字符串Process处理
 * @param  comX 串口编号
 * @param  str 输入字符串
 * @param  len 长度
 * @return 无返回值
 */
void CMD_StrProcess(uint8_t comX, char *str, uint16_t len);
/**
 * @brief  设置NotFound回调
 * @param  callback 回调函数指针
 * @return 无返回值
 */
void CMD_StrSetNotFoundCallback(CmdStringNotFoundCallback_T callback);

/* 初始化函数 */
/**
 * @brief  初始化CMD字符串
 * @return 无返回值
 */
void CMD_StrInit(void);
/**
 * @brief  初始化CMD字符串Base
 * @return 无返回值
 */
void CMD_StrBaseInit(void);

/* 工具函数 */
/**
 * @brief  读取Dfa
 * @param  comX 串口编号
 * @param  rxData rxData 数据指针
 * @param  rxDataLength rxDataLength 整数参数
 * @return 无返回值
 */
void CMD_StrReadDfa(uint8_t comX, uint8_t *rxData, uint16_t rxDataLength);

#ifdef __cplusplus
}
#endif

#endif

#ifndef __EXPRESSION_H
#define __EXPRESSION_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <stdint.h>

#include "bsp_system.h"

#define EXPR_MAX_EXPRESSION_LENGTH    512
#define EXPR_MAX_ERROR_MSG_LENGTH     80
#define EXPR_MAX_VARIABLE_NAME_LENGTH 32
#define EXPR_MAX_OPERATOR_LENGTH      4
#define EXPR_MAX_FUNCTION_LENGTH      8
#define EXPR_FLOAT_EPSILON            1e-3
#define EXPR_MAX_SYNTAX_NODES         128  // 语法树节点池大小

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  表达式求值错误码枚举
 */
typedef enum __ErrorType_T
{
    EXPR_ERROR_NONE = 0,
    EXPR_ERROR_VAR_NOT_FOUND,
    EXPR_ERROR_SYNTAX_ERROR,
    EXPR_ERROR_DIV_BY_ZERO,
    EXPR_ERROR_INVALID_EXPR,
    EXPR_ERROR_EXPR_NODE_POOL_EXHAUSTED
} ErrorType_T;

/**
 * @brief  表达式值类型枚举
 */
typedef enum __ValueType_T
{
    EXPR_VALUE_TYPE_BOOL = 0,
    EXPR_VALUE_TYPE_NUMBER,  // 浮点数类型
    EXPR_VALUE_TYPE_UNKNOWN
} ValueType_T;

/**
 * @brief  表达式词法单元类型枚举
 */
typedef enum __TokenType_T
{
    EXPR_TOKEN_EOF = 0,   // 结束符号
    EXPR_TOKEN_NUMBER,    // 数字字面量
    EXPR_TOKEN_VARIABLE,  // 变量标识符
    EXPR_TOKEN_FUNCTION,  // 函数标识符
    EXPR_TOKEN_COMMA,     // 参数分隔符
    EXPR_TOKEN_CONSTANT,  // 常量标记
    EXPR_TOKEN_ASSIGN,    /* := */
    EXPR_TOKEN_PLUS,      /* + */
    EXPR_TOKEN_MINUS,     /* - */
    EXPR_TOKEN_MUL,       /* * */
    EXPR_TOKEN_DIV,       /* / */
    EXPR_TOKEN_MOD,       /* % */
    EXPR_TOKEN_POW,       /* ^ */
    EXPR_TOKEN_GT,        /* > */
    EXPR_TOKEN_LT,        /* < */
    EXPR_TOKEN_EQ,        /* = */
    EXPR_TOKEN_GE,        /* >= */
    EXPR_TOKEN_LE,        /* <= */
    EXPR_TOKEN_NE,        /* != */
    EXPR_TOKEN_AND,       /* & */
    EXPR_TOKEN_OR,        /* | */
    EXPR_TOKEN_NOT,       /* ! */
    EXPR_TOKEN_LPAREN,    /* ( */
    EXPR_TOKEN_RPAREN,    /* ) */
} TokenType_T;

// 语法树节点类型
/**
 * @brief  表达式语法树节点类型枚举
 */
typedef enum __NodeType_T
{
    EXPR_NODE_NUMBER = 0,  // 数字节点
    EXPR_NODE_VARIABLE,    // 变量节点
    EXPR_NODE_UNARY_OP,    // 一元操作符节点
    EXPR_NODE_BINARY_OP,   // 二元操作符节点
    EXPR_NODE_FUNCTION,    // 函数调用节点
    EXPR_NODE_CONSTANT,    // 常量节点
    EXPR_NODE_ASSIGNMENT,  // 赋值节点
} NodeType_T;

// 函数类型枚举
/**
 * @brief  表达式支持的内置函数类型枚举
 */
typedef enum __FunctionType_T
{
    EXPR_FUNC_UNKNOW,
    EXPR_FUNC_SIN,
    EXPR_FUNC_COS,
    EXPR_FUNC_TAN,
    EXPR_FUNC_ASIN,
    EXPR_FUNC_ACOS,
    EXPR_FUNC_ATAN,
    EXPR_FUNC_SINH,
    EXPR_FUNC_COSH,
    EXPR_FUNC_TANH,
    EXPR_FUNC_LN,
    EXPR_FUNC_LOG10,
    EXPR_FUNC_EXP,
    EXPR_FUNC_POW,
    EXPR_FUNC_SQRT,
    EXPR_FUNC_ABS,
    EXPR_FUNC_CEIL,
    EXPR_FUNC_FLOOR,
    EXPR_FUNC_ROUND,
    EXPR_FUNC_MAX,
    EXPR_FUNC_MIN,
    EXPR_FUNC_IF,
    EXPR_FUNC_SUM
} FunctionType_T;

/**
 * @brief  表达式词法单元，记录类型、数值、位置与函数信息
 */
typedef struct __Token_T
{
    TokenType_T type;
    float numberValue;
    uint16_t variableIndex;
    int position;
    FunctionType_T funcType;
    int funcNameStart;
    int funcNameLength;
} Token_T;

/**
 * @brief  表达式求值结果，区分布尔值与浮点数
 */
typedef struct __Value_T
{
    ValueType_T type;
    union
    {
        float numberValue;     // 浮点数值
        uint8_t boolValue;  // 布尔值
    };
} Value_T;

/**
 * @brief  表达式变量表项，保存变量名与当前值
 */
typedef struct __Variable_T
{
    const char *Name;
    float value;
} Variable_T;

/**
 * @brief  表达式解析器运行态，保存输入、位置、词法单元与错误缓冲
 */
typedef struct __Parser_T
{
    const char *input;
    uint16_t position;
    Token_T currentToken;
    ErrorType_T error;
    Variable_T *variables;
    uint16_t variableCount;
    const Variable_T *constants;
    uint16_t constantCount;
    char errorMsg[EXPR_MAX_ERROR_MSG_LENGTH];
} Parser_T;

// 函数信息结构
/**
 * @brief  内置函数元信息，记录允许的参数个数范围
 */
typedef struct __FunctionInfo_T
{
    const char *Name;
    FunctionType_T type;
    uint8_t minArgs;
    uint8_t maxArgs;
} FunctionInfo_T;

// 语法树节点结构
/**
 * @brief  语法树节点，保存类型、运算符、值及子树或参数链
 */
typedef struct __Node_T
{
    NodeType_T type;
    TokenType_T op;           // 用于运算符节点
    FunctionType_T funcType;  // 用于函数节点
    Value_T value;            // 节点值
    union
    {
        float numberValue;
        uint16_t variableIndex;
        uint16_t constantIndex;
        struct
        {
            struct __Node_T *left;
            struct __Node_T *right;
        } children;
        struct
        {
            struct __Node_T *argRoot;  // 参数链表头节点
            uint8_t argCount;    // 参数个数
        } function;
    } data;
} Node_T;

/**
 * @brief  打印Functions
 * @param  buffer 数据缓冲区
 * @param  length 缓冲区长度
 * @return 无返回值
 */
void Expr_PrintFunctions(char *buffer, uint32_t length);
/**
 * @brief  设置变量
 * @param  Name 名称输出指针
 * @param  value 数值
 * @return 返回状态码，0 表示成功
 */
uint8_t Expr_SetVariable(const char *Name, float value);
/**
 * @brief  打印树
 * @param  node 节点指针
 * @param  depth depth 整数参数
 * @param  buffer 数据缓冲区
 * @param  length 缓冲区长度
 * @return 无返回值
 */
void Expr_PrintTree(Node_T *node, int depth, char *buffer, uint32_t length);
/**
 * @brief  打印Variables
 * @param  buffer 数据缓冲区
 * @param  length 缓冲区长度
 * @return 无返回值
 */
void Expr_PrintVariables(char *buffer, uint32_t length);
/**
 * @brief  求值表达式
 * @param  expr 表达式字符串
 * @param  hasError hasError 数据指针
 * @param  buffer 数据缓冲区
 * @param  length 缓冲区长度
 * @return 返回数据指针，失败时返回 NULL
 */
Node_T *Expr_EvaluateExpression(const char *expr, uint8_t *hasError, char *buffer, uint32_t length);
/**
 * @brief  计算表达式
 * @param  expr 表达式字符串
 * @param  result 结果指针
 * @param  error error 字符串指针
 * @param  errorLength errorLength 整数参数
 * @return 返回状态码，0 表示成功
 */
uint8_t Expr_Calculate(const char *expr, Value_T *result, char *error, uint32_t errorLength);
/**
 * @brief  获取变量
 * @param  Name 名称输出指针
 * @param  value 数值
 * @return 返回状态码，0 表示成功
 */
uint8_t Expr_GetVariable(const char *Name, float *value);
/**
 * @brief  获取变量Names
 * @param  names names 字符串指针
 * @param  maxCount maxCount 整数参数
 * @return 返回状态码，0 表示成功
 */
uint16_t Expr_GetVariableNames(const char **names, uint16_t maxCount);
/**
 * @brief  获取变量数量
 * @return 返回状态码，0 表示成功
 */
uint16_t Expr_GetVariableCount(void);

#ifdef __cplusplus
}
#endif

#endif /* __FF_MATH_H */

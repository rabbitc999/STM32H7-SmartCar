#ifndef __EXPRESSION_PARSER_H
#define __EXPRESSION_PARSER_H

#include "expression.h"
#include "expression_var.h"

/**
 * @brief  读取并返回表达式的下一个词法单元
 * @param  parser parser 数据指针
 * @return 无返回值
 */
static void Expr_NextToken(Parser_T *parser);
/**
 * @brief  解析Or
 * @param  parser parser 数据指针
 * @return 返回数据指针，失败时返回 NULL
 */
static Node_T *Expr_ParseOr(Parser_T *parser);
/**
 * @brief  解析And
 * @param  parser parser 数据指针
 * @return 返回数据指针，失败时返回 NULL
 */
static Node_T *Expr_ParseAnd(Parser_T *parser);
/**
 * @brief  解析Relation
 * @param  parser parser 数据指针
 * @return 返回数据指针，失败时返回 NULL
 */
static Node_T *Expr_ParseRelation(Parser_T *parser);
/**
 * @brief  解析Add
 * @param  parser parser 数据指针
 * @return 返回数据指针，失败时返回 NULL
 */
static Node_T *Expr_ParseAdd(Parser_T *parser);
/**
 * @brief  解析Mul
 * @param  parser parser 数据指针
 * @return 返回数据指针，失败时返回 NULL
 */
static Node_T *Expr_ParseMul(Parser_T *parser);
/**
 * @brief  解析Unary
 * @param  parser parser 数据指针
 * @return 返回数据指针，失败时返回 NULL
 */
static Node_T *Expr_ParseUnary(Parser_T *parser);
/**
 * @brief  解析Primary
 * @param  parser parser 数据指针
 * @return 返回数据指针，失败时返回 NULL
 */
static Node_T *Expr_ParsePrimary(Parser_T *parser);
/**
 * @brief  创建节点
 * @param  type 类型
 * @return 返回数据指针，失败时返回 NULL
 */
static Node_T *Expr_CreateNode(NodeType_T type);
/**
 * @brief  解析Assignment
 * @param  parser parser 数据指针
 * @return 返回数据指针，失败时返回 NULL
 */
static Node_T *Expr_ParseAssignment(Parser_T *parser);
/**
 * @brief  计算函数数值
 * @param  node 节点指针
 * @param  parser parser 数据指针
 * @return 返回ErrorType_T类型结果
 */
static ErrorType_T Expr_CalculateFunctionValue(Node_T *node, Parser_T *parser);
/**
 * @brief  解析Comma表达式
 * @param  parser parser 数据指针
 * @return 返回数据指针，失败时返回 NULL
 */
static Node_T *Expr_ParseCommaExpression(Parser_T *parser);
/**
 * @brief  解析指数
 * @param  parser parser 数据指针
 * @return 返回数据指针，失败时返回 NULL
 */
static Node_T *Expr_ParseExp(Parser_T *parser);
/**
 * @brief  设置错误
 * @param  parser parser 数据指针
 * @param  error error 输入参数
 * @param  msg msg 字符串指针
 * @return 无返回值
 */
static void Expr_SetError(Parser_T *parser, ErrorType_T error, const char *msg);
/**
 * @brief  查找函数
 * @param  Name 名称输出指针
 * @param  length 缓冲区长度
 * @return 返回FunctionType_T类型结果
 */
static FunctionType_T Expr_FindFunction(const char *Name, uint32_t length);

#endif /* __EXPRESSION_VAR_H */
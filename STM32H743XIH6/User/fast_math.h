#ifndef __FF_MATH_H
#define __FF_MATH_H

#define FLOAT_CALC_EPS 1e-4f

#ifndef M_PI
#define M_PI 3.14159265358979f
#endif
#ifndef LN_2
#define LN_2 0.69314718055994f
#endif

#ifdef __cplusplus
extern "C" {
#endif

// 普通计算函数
/**
 * @brief  初始化Math
 * @return 无返回值
 */
void Math_Init(void);
/**
 * @brief  Math正弦处理
 * @param  x X 坐标或输入值
 * @return 返回计算得到的浮点结果
 */
float Math_Sin(float x);
/**
 * @brief  Math余弦处理
 * @param  x X 坐标或输入值
 * @return 返回计算得到的浮点结果
 */
float Math_Cos(float x);
/**
 * @brief  Math正切处理
 * @param  x X 坐标或输入值
 * @return 返回计算得到的浮点结果
 */
float Math_Tan(float x);
/**
 * @brief  Math反正切处理
 * @param  y Y 坐标或输入值
 * @param  x X 坐标或输入值
 * @return 返回计算得到的浮点结果
 */
float Math_Atan2(float y, float x);
/**
 * @brief  Math指数处理
 * @param  x X 坐标或输入值
 * @return 返回计算得到的浮点结果
 */
float Math_Exp(float x);
/**
 * @brief  Math对数处理
 * @param  x X 坐标或输入值
 * @return 返回计算得到的浮点结果
 */
float Math_Log(float x);
/**
 * @brief  MathInv平方根处理
 * @param  x X 坐标或输入值
 * @return 返回计算得到的浮点结果
 */
float Math_InvSqrt(float x);
/**
 * @brief  Math平方根处理
 * @param  x X 坐标或输入值
 * @return 返回计算得到的浮点结果
 */
float Math_Sqrt(float x);
/**
 * @brief  Math反正弦处理
 * @param  x X 坐标或输入值
 * @return 返回计算得到的浮点结果
 */
float Math_Asin(float x);
/**
 * @brief  Math反余弦处理
 * @param  x X 坐标或输入值
 * @return 返回计算得到的浮点结果
 */
float Math_Acos(float x);

// 计算右尾概率
/**
 * @brief  MathFDist处理
 * @param  F 滤波器指针
 * @param  m 模型指针
 * @param  n n 浮点参数
 * @return 返回计算得到的浮点结果
 */
float Math_FDist(float F, float m, float n);
/**
 * @brief  MathTDist处理
 * @param  t t 浮点参数
 * @param  n n 浮点参数
 * @return 返回计算得到的浮点结果
 */
float Math_TDist(float t, float n);
/**
 * @brief  MathChiDist处理
 * @param  x X 坐标或输入值
 * @param  n n 浮点参数
 * @return 返回计算得到的浮点结果
 */
float Math_ChiDist(float x, float n);
/**
 * @brief  MathNormDist处理
 * @param  x X 坐标或输入值
 * @return 返回计算得到的浮点结果
 */
float Math_NormDist(float x);

// 欧拉积分
/**
 * @brief  MathLn伽马函数处理
 * @param  x X 坐标或输入值
 * @return 返回计算得到的浮点结果
 */
float Math_LnGamma(float x);
/**
 * @brief  Math伽马函数处理
 * @param  x X 坐标或输入值
 * @return 返回计算得到的浮点结果
 */
float Math_Gamma(float x);
/**
 * @brief  Math贝塔函数处理
 * @param  z Z 坐标或输入值
 * @param  w w 浮点参数
 * @return 返回计算得到的浮点结果
 */
float Math_Beta(float z, float w);
    
#ifdef __cplusplus
}
#endif

#endif  /* __FF_MATH_H */

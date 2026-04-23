#ifndef __GUI_USER_MANDELBROT_H
#define __GUI_USER_MANDELBROT_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "gui.h"

/* 曼德布罗集状态枚举 */
typedef enum tagMandelbrotState_T
{
    MANDELBROT_STATE_IDLE,        /* 空闲状态 */
    MANDELBROT_STATE_CALCULATING, /* 计算中 */
    MANDELBROT_STATE_DISPLAYING,  /* 显示中 */
    MANDELBROT_STATE_ERROR        /* 错误状态 */
} MandelbrotState_T;

/* 曼德布罗集显示模式枚举 */
typedef enum tagMandelbrotMode_T
{
    MANDELBROT_MODE_COLOR,        /* 彩色模式 */
    MANDELBROT_MODE_MONOCHROME    /* 单色模式 */
} MandelbrotMode_T;

/* 操作模式 */
typedef enum tagMandelbrotOperationMode_T
{
    MANDELBROT_MODE_ZOOM,      /* 缩放模式 */
    MANDELBROT_MODE_ITERATION, /* 迭代模式 */
    MANDELBROT_MODE_COORDINATE /* 坐标选择模式 */
} MandelbrotOperationMode_T;

/* 曼德布罗集配置结构体 */
typedef struct tagMandelbrotConfig_T
{
    float centerX;        /* 中心点X坐标 */
    float centerY;        /* 中心点Y坐标 */
    float zoomLevel;      /* 缩放级别 */
    uint16_t maxIterations; /* 最大迭代次数 */
    uint16_t Width;       /* 显示宽度 */
    uint16_t Height;      /* 显示高度 */
    MandelbrotMode_T displayMode; /* 显示模式 */
} MandelbrotConfig_T;

/* 曼德罗特集实例结构体 */
typedef struct tagMandelbrot_T
{
    MandelbrotConfig_T config;    /* 配置参数 */
    uint16_t* pixelBuffer;         /* 像素缓冲区 */
    uint32_t calculationTime;      /* 计算耗时(ms) */
    uint32_t frameCount;          /* 帧计数 */
    MandelbrotState_T state;      /* 当前状态 */
    uint8_t InitFlag;             /* 初始化标志 */
    char statusMessage[128];       /* 状态信息 */
} Mandelbrot_T;

/* 关键坐标点结构体 */
typedef struct tagMandelbrotKeyPoint_T
{
    float centerX;
    float centerY;
    float zoomLevel;
    const char* Name;
} MandelbrotKeyPoint_T;

/* 预定义的关键坐标点 */
extern const MandelbrotKeyPoint_T g_KeyPoints[];
extern const uint8_t g_KeyPointCount;

/* 曼德布罗集函数声明 */
void Mandelbrot_Init(void);
void Mandelbrot_Deinit(void);
void Mandelbrot_Calculate(Mandelbrot_T* instance);
void Mandelbrot_Draw(Mandelbrot_T* instance);
void Mandelbrot_DrawInterface(Mandelbrot_T* instance);
void Mandelbrot_StartCalculation(Mandelbrot_T* instance);
uint8_t Mandelbrot_CalculateBatch(Mandelbrot_T* instance);
uint16_t Mandelbrot_Function(GUI_FuncItem_T* sender, GUI_MenuParam_T *param);

/* 外部变量声明 */
extern Mandelbrot_T g_Mandelbrot;

#ifdef __cplusplus
}
#endif

#endif

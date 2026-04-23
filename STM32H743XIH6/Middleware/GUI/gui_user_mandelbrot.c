#include "gui.h"
#include "gui_user_mandelbrot.h"

#include "bsp_system.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>

/* 全局变量实例 */
Mandelbrot_T g_Mandelbrot;

/* 局部静态变量 */
static uint32_t s_LastDrawTick = 0;
static uint8_t s_ChangeFlag = 0;
static uint32_t s_CalculationStartTime = 0;  /* 计算开始时间 */
static uint16_t s_CurrentRow = 0;            /* 当前行索引 */
static uint8_t s_OperationMode = 0;  /* 0:缩放模式, 1:迭代模式 */

/* 颜色表定义 */
static const uint16_t s_ColorTable[] = {
    GUI_BLACK, GUI_BLUE, GUI_GREEN, GUI_CYAN, GUI_RED, GUI_MAGENTA, 
    GUI_YELLOW, GUI_WHITE, GUI_GRAY, GUI_LIGHT_BLUE, GUI_LIGHT_GREEN,
    GUI_LIGHT_CYAN, GUI_LIGHT_RED, GUI_LIGHT_MAGENTA, GUI_LIGHT_YELLOW
};

/* 关键坐标点定义 */
const MandelbrotKeyPoint_T g_KeyPoints[] = {
    {-0.75f,    0.0f,     500.0f,   "两圆大尖"},
    {-0.5f,     0.0f,     100.0f,   "经典视图"},
    {-0.7269f,  0.1889f,  5000.0f,  "螺旋区域"},
    {-0.75f,   -0.1f,     1000.0f,  "海马谷  "},
    {-0.8f,     0.156f,   10000.0f, "细节1   "},
    {-0.74529f, 0.11307f, 20000.0f, "细节2   "},
    {-0.16f,    1.0407f,  500.0f,   "迷你集  "},
    {0.3515f,   0.0f,     1000.0f,  "分支末端"}
};

const uint8_t g_KeyPointCount = sizeof(g_KeyPoints) / sizeof(MandelbrotKeyPoint_T);

/* 添加静态变量 */
static uint8_t s_SelectedKeyPoint = 0;  /* 当前选中的关键点索引 */

#define COLOR_TABLE_SIZE (sizeof(s_ColorTable) / sizeof(uint16_t))
#define ROWS_PER_BATCH 5  /* 每批计算的行数 */

/**
 * @brief 计算曼德布罗集单个点的迭代次数
 * @param x0 实部起始值
 * @param y0 虚部起始值
 * @param maxIterations 最大迭代次数
 * @return 迭代次数
 */
static uint16_t Mandelbrot_CalculatePoint(float x0, float y0, uint16_t maxIterations)
{
    float x = 0.0f;
    float y = 0.0f;
    uint16_t iteration = 0;
    
    while (x * x + y * y <= 4.0f && iteration < maxIterations)
    {
        float xTemp = x * x - y * y + x0;
        y = 2.0f * x * y + y0;
        x = xTemp;
        iteration++;
    }
    
    return iteration;
}

/**
 * @brief 获取颜色值
 * @param iteration 迭代次数
 * @param maxIterations 最大迭代次数
 * @param mode 显示模式
 * @return 颜色值
 */
static uint16_t Mandelbrot_GetColor(uint16_t iteration, uint16_t maxIterations, MandelbrotMode_T mode)
{
    if (iteration == maxIterations) { return GUI_BLACK; }

    switch (mode)
    {
    case MANDELBROT_MODE_COLOR:
        return s_ColorTable[iteration % COLOR_TABLE_SIZE];
    case MANDELBROT_MODE_MONOCHROME:
        return (iteration % 2) ? GUI_WHITE : GUI_BLACK;
    default:
        return GUI_BLACK;
    }
}

/**
 * @brief 初始化曼德布罗集
 */
void Mandelbrot_Init(void)
{
    /* 清除缓存 */
    Mandelbrot_Deinit();
    
    /* 初始化配置参数 */
    g_Mandelbrot.config.centerX = -0.75f;
    g_Mandelbrot.config.centerY = 0.0f;
    g_Mandelbrot.config.zoomLevel = 100.0f;
    g_Mandelbrot.config.maxIterations = 100;
    g_Mandelbrot.config.Width = 240;
    g_Mandelbrot.config.Height = 200;
    g_Mandelbrot.config.displayMode = MANDELBROT_MODE_COLOR;
    
    /* 分配像素缓冲区 */
    g_Mandelbrot.pixelBuffer = (uint16_t*)Memory_Malloc(MP_RAM_EX, g_Mandelbrot.config.Width * g_Mandelbrot.config.Height * sizeof(uint16_t));
    
    if (g_Mandelbrot.pixelBuffer != NULL)
    {
        g_Mandelbrot.state = MANDELBROT_STATE_IDLE;
        g_Mandelbrot.InitFlag = 1;
        g_Mandelbrot.frameCount = 0;
        s_CurrentRow = 0;
        snprintf(g_Mandelbrot.statusMessage, sizeof(g_Mandelbrot.statusMessage), "初始化完成");
    }
    else
    {
        g_Mandelbrot.state = MANDELBROT_STATE_ERROR;
        snprintf(g_Mandelbrot.statusMessage, sizeof(g_Mandelbrot.statusMessage), "内存分配失败");
    }
}

/**
 * @brief 释放曼德布罗集资源
 */
void Mandelbrot_Deinit(void)
{
    if (g_Mandelbrot.pixelBuffer != NULL)
    {
        Memory_Free(MP_RAM_EX, g_Mandelbrot.pixelBuffer);
        g_Mandelbrot.pixelBuffer = NULL;
    }
    
    g_Mandelbrot.InitFlag = 0;
    g_Mandelbrot.state = MANDELBROT_STATE_IDLE;
    s_CurrentRow = 0;
}

/**
 * @brief 开始计算曼德布罗集（初始化计算参数）
 * @param instance 曼德布罗集实例
 */
void Mandelbrot_StartCalculation(Mandelbrot_T* instance)
{
    if (instance == NULL || instance->pixelBuffer == NULL)
    {
        return;
    }
    
    /* 记录计算开始时间 */
    s_CalculationStartTime = HAL_GetTick();
    s_CurrentRow = 0;
    instance->state = MANDELBROT_STATE_CALCULATING;
    
    snprintf(instance->statusMessage, sizeof(instance->statusMessage), "开始计算...");
}

/**
 * @brief 执行一批曼德布罗集计算
 * @param instance 曼德布罗集实例
 * @return 1:计算继续 0:计算完成
 */
uint8_t Mandelbrot_CalculateBatch(Mandelbrot_T* instance)
{
    if (instance == NULL || instance->pixelBuffer == NULL || instance->state != MANDELBROT_STATE_CALCULATING)
    {
        return 0;
    }
    
    /* 修复坐标范围计算 - 使用合适的缩放比例 */
    float range = 2.0f / (instance->config.zoomLevel / 80.0f);  /* 调整缩放比例 */
    float xMin = instance->config.centerX - range;
    float xMax = instance->config.centerX + range;
    float yMin = instance->config.centerY - range;
    float yMax = instance->config.centerY + range;
    
    float xStep = (xMax - xMin) / instance->config.Width;
    float yStep = (yMax - yMin) / instance->config.Height;
    
    /* 计算当前批次的行 */
    uint16_t endRow = s_CurrentRow + ROWS_PER_BATCH;
    if (endRow > instance->config.Height)
    {
        endRow = instance->config.Height;
    }
    
    /* 逐点计算当前批次 */
    for (uint16_t y = s_CurrentRow; y < endRow; y++)
    {
        float y0 = yMin + y * yStep;
        
        for (uint16_t x = 0; x < instance->config.Width; x++)
        {
            float x0 = xMin + x * xStep;
            /* 直接使用计算出的坐标，不再进行额外缩放 */
            uint16_t iteration = Mandelbrot_CalculatePoint(x0, y0, instance->config.maxIterations);
            
            /* 存储迭代次数到缓冲区 */
            uint32_t index = y * instance->config.Width + x;
            instance->pixelBuffer[index] = Mandelbrot_GetColor(iteration, instance->config.maxIterations, instance->config.displayMode);
        }
    }
    
    /* 更新进度 */
    uint16_t progress = (endRow * 100) / instance->config.Height;
    snprintf(instance->statusMessage, sizeof(instance->statusMessage), "计算中... %d%%", progress);
    s_ChangeFlag = 1;
    
    /* 检查是否完成 */
    if (endRow >= instance->config.Height)
    {
        instance->calculationTime = HAL_GetTick() - s_CalculationStartTime;
        instance->frameCount++;
        instance->state = MANDELBROT_STATE_DISPLAYING;
        
        snprintf(instance->statusMessage, sizeof(instance->statusMessage), "计算完成 耗时:%ums 帧:%u", instance->calculationTime, instance->frameCount);
        s_ChangeFlag = 1;
        
        return 0;
    }
    
    /* 更新下一批次的起始行 */
    s_CurrentRow = endRow;
    return 1;
}

/**
 * @brief 绘制曼德布罗集
 * @param instance 曼德布罗集实例
 */
void Mandelbrot_Draw(Mandelbrot_T* instance)
{
    if (instance == NULL || instance->pixelBuffer == NULL) { return; }
    
    /* 限制绘制频率 */
    uint32_t currentTick = HAL_GetTick();
    if (currentTick - s_LastDrawTick < 100) { return; }
    s_LastDrawTick = currentTick;
    
    /* 绘制曼德布罗集 */
    GUI_LCD_DrawBuffer(0, 40, instance->config.Width, instance->config.Height, (uint16_t*)instance->pixelBuffer);
}

/**
 * @brief 绘制主界面
 * @param instance 曼德布罗集实例
 */
void Mandelbrot_DrawMainInterface(Mandelbrot_T* instance)
{
    GUI_LCD_FillColor(0, 0, 240, 20, GUI_BLUE);
    GUI_LCD_ShowString(0, 2, "曼德布罗集性能测试              ", GUI_WHITE, GUI_BLUE);
    GUI_LCD_ShowString(0, 22, "状态:", GUI_WHITE, GUI_BLACK);
    GUI_LCD_ShowString(116, 22, "模式:", GUI_WHITE, GUI_BLACK);
    GUI_LCD_ShowString(0, 242, "缩放:", GUI_WHITE, GUI_BLACK);
    GUI_LCD_ShowString(100, 242, "迭代:", GUI_WHITE, GUI_BLACK);
    GUI_LCD_ShowString(0, 282, "模式键:切换模式(长按退出)", GUI_WHITE, GUI_BLACK);
    GUI_LCD_ShowString(0, 302, "确定键:执行操作", GUI_WHITE, GUI_BLACK);
}

/**
 * @brief 绘制操作界面
 * @param instance 曼德布罗集实例
 */
void Mandelbrot_DrawInterface(Mandelbrot_T* instance)
{
    if (instance == NULL)
    {
        return;
    }
    
    /* 绘制状态 */
    switch (instance->state)
    {
    case MANDELBROT_STATE_IDLE:
        GUI_LCD_ShowString(40, 22, "就绪    ", GUI_GREEN, GUI_BLACK);
        break;
    case MANDELBROT_STATE_CALCULATING:
        GUI_LCD_ShowString(40, 22, "计算中  ", GUI_CYAN, GUI_BLACK);
        break;
    case MANDELBROT_STATE_DISPLAYING:
        GUI_LCD_ShowString(40, 22, "显示中  ", GUI_YELLOW, GUI_BLACK);
        break;
    case MANDELBROT_STATE_ERROR:
        GUI_LCD_ShowString(40, 22, "错误    ", GUI_RED, GUI_BLACK);
        break;
    }
    
    /* 绘制操作模式 */
    switch (s_OperationMode)
    {
    case MANDELBROT_MODE_ZOOM:
        GUI_LCD_ShowString(164, 22, "修改缩放", GUI_GREEN, GUI_BLACK);
        break;
    case MANDELBROT_MODE_ITERATION:
        GUI_LCD_ShowString(164, 22, "修改迭代", GUI_CYAN, GUI_BLACK);
        break;
    case MANDELBROT_MODE_COORDINATE:
        GUI_LCD_ShowString(164, 22, "选择坐标", GUI_MAGENTA, GUI_BLACK);
        break;
    }
    
    /* 在坐标选择模式下显示当前选中的关键点 */
    if (s_OperationMode == MANDELBROT_MODE_COORDINATE)
    {
        GUI_LCD_FillColor(0, 40, 200, 100, GUI_BLACK);
        GUI_LCD_ShowString(0, 42, "关键点:", GUI_WHITE, GUI_BLACK);
        GUI_LCD_ShowString(60, 42, g_KeyPoints[s_SelectedKeyPoint].Name, GUI_YELLOW, GUI_BLACK);
        
        /* 显示关键点坐标 */
        char coord_str[32];
        snprintf(coord_str, sizeof(coord_str), "(%.3f,%.3f)", 
                g_KeyPoints[s_SelectedKeyPoint].centerX, 
                g_KeyPoints[s_SelectedKeyPoint].centerY);
        GUI_LCD_ShowString(0, 62, coord_str, GUI_CYAN, GUI_BLACK);
        
        /* 显示缩放级别 */
        snprintf(coord_str, sizeof(coord_str), "缩放:%.0f", g_KeyPoints[s_SelectedKeyPoint].zoomLevel);
        GUI_LCD_ShowString(120, 62, coord_str, GUI_CYAN, GUI_BLACK);
        
        /* 提示信息 */
        GUI_LCD_ShowString(0, 82, "上下:选择  确定:跳转", GUI_WHITE, GUI_BLACK);
    }
    
    /* 绘制参数信息 */
    GUI_LCD_ShowNumber(150, 240, instance->config.maxIterations, 4, GUI_YELLOW, GUI_BLACK, FALSE);
    GUI_LCD_ShowFloatNumber(40, 240, instance->config.zoomLevel, 5, 1, GUI_YELLOW, GUI_BLACK, FALSE);
    GUI_LCD_ShowStringBlock(0, 260, 240, 20, instance->statusMessage, GUI_YELLOW, GUI_BLACK);
}

/**
 * @brief 处理按键输入
 */
static void Mandelbrot_HandleKey(void)
{
    /* UP键处理 */
    if (Key_IsClicked(KEY_UP))
    {
        switch (s_OperationMode)
        {
        case MANDELBROT_MODE_ZOOM:  /* 缩放模式：放大 */
            if (g_Mandelbrot.config.zoomLevel <= 99999)
            {
                g_Mandelbrot.config.zoomLevel *= 1.5f;
                Mandelbrot_StartCalculation(&g_Mandelbrot);
                s_ChangeFlag = 1;
            }
            else
            {
                g_Mandelbrot.config.zoomLevel = 99999;
            }
            break;
            
        case MANDELBROT_MODE_ITERATION:  /* 迭代模式：增加迭代次数 */
            if (g_Mandelbrot.config.maxIterations <= 9999)
            {
                g_Mandelbrot.config.maxIterations *= 1.5f;
                Mandelbrot_StartCalculation(&g_Mandelbrot);
                s_ChangeFlag = 1;
            }
            else
            {
                g_Mandelbrot.config.maxIterations = 9999;
            }
            break;
            
        case MANDELBROT_MODE_COORDINATE:  /* 坐标选择模式：上一个关键点 */
            if (s_SelectedKeyPoint > 0)
            {
                s_SelectedKeyPoint--;
            }
            else
            {
                s_SelectedKeyPoint = g_KeyPointCount - 1;  /* 循环到最后一个 */
            }
            s_ChangeFlag = 1;
            break;
        }
    }
    
    /* DOWN键处理 */
    if (Key_IsClicked(KEY_DOWN))
    {
        switch (s_OperationMode)
        {
        case MANDELBROT_MODE_ZOOM:  /* 缩放模式：缩小 */
            if (g_Mandelbrot.config.zoomLevel >= 0.1f)
            {
                g_Mandelbrot.config.zoomLevel /= 1.5f;
                Mandelbrot_StartCalculation(&g_Mandelbrot);
                s_ChangeFlag = 1;
            }
            else
            {
                g_Mandelbrot.config.zoomLevel = 0.1f;
            }
            break;
            
        case MANDELBROT_MODE_ITERATION:  /* 迭代模式：减少迭代次数 */
            if (g_Mandelbrot.config.maxIterations >= 1)
            {
                g_Mandelbrot.config.maxIterations /= 1.5f;
                Mandelbrot_StartCalculation(&g_Mandelbrot);
                s_ChangeFlag = 1;
            }
            else
            {
                g_Mandelbrot.config.maxIterations = 1;
            }
            break;
            
        case MANDELBROT_MODE_COORDINATE:  /* 坐标选择模式：下一个关键点 */
            s_SelectedKeyPoint = (s_SelectedKeyPoint + 1) % g_KeyPointCount;
            s_ChangeFlag = 1;
            break;
        }
    }
    
    /* ENTER键处理 */
    if (Key_IsClicked(KEY_ENTER))
    {
        if (s_OperationMode == MANDELBROT_MODE_COORDINATE)
        {
            /* 应用选中的关键坐标点 */
            g_Mandelbrot.config.centerX = g_KeyPoints[s_SelectedKeyPoint].centerX;
            g_Mandelbrot.config.centerY = g_KeyPoints[s_SelectedKeyPoint].centerY;
            g_Mandelbrot.config.zoomLevel = g_KeyPoints[s_SelectedKeyPoint].zoomLevel;
            
            /* 自动调整迭代次数以适应缩放级别 */
            if (g_Mandelbrot.config.zoomLevel > 1000)
            {
                g_Mandelbrot.config.maxIterations = 200;
            }
            else if (g_Mandelbrot.config.zoomLevel > 5000)
            {
                g_Mandelbrot.config.maxIterations = 500;
            }
            
            Mandelbrot_StartCalculation(&g_Mandelbrot);
            snprintf(g_Mandelbrot.statusMessage, sizeof(g_Mandelbrot.statusMessage), 
                    "跳转到: %s", g_KeyPoints[s_SelectedKeyPoint].Name);
        }
        else
        {
            Mandelbrot_StartCalculation(&g_Mandelbrot);
        }
        s_ChangeFlag = 1;
    }
    
    /* MODE键处理 */
    if (Key_IsClicked(KEY_MODE))
    {
        /* 循环切换三种模式 */
        s_OperationMode = (s_OperationMode + 1) % 3;
        s_ChangeFlag = 1;
    }
}

/**
 * @brief 曼德布罗集主函数
 * @param sender 事件发送者
 * @param key 按键值
 * @param state 当前状态
 * @param InitFlag 初始化标志
 * @return 下一个状态
 */
uint16_t Mandelbrot_Function(GUI_FuncItem_T* sender, GUI_MenuParam_T *param)
{
    /* 首次进入时初始化 */
    if (param->InitFlag != 0)
    {
        GUI_LCD_SetShowFont(GUI_FONT_TYPE_GB2312_16);
        GUI_LCD_FillColor(0, 0, 240, 320, GUI_BLACK);
        Key_ClearAll();
        Mandelbrot_Init();
        Mandelbrot_DrawMainInterface(&g_Mandelbrot);
        s_OperationMode = 0;  /* 初始化为缩放模式 */
        
        if (g_Mandelbrot.InitFlag)
        {
            Mandelbrot_StartCalculation(&g_Mandelbrot);
        }
        
        return 1;
    }
    
    /* 处理按键输入 */
    Mandelbrot_HandleKey();
    
    /* 长按MODE键退出 */
    if (Key_IsLongPressed(KEY_MODE))
    {
        Mandelbrot_Deinit();
        GUI_ExitPage(param->baseUI);
        return 0;
    }
    
    /* 如果正在计算，执行一批计算 */
    if (g_Mandelbrot.state == MANDELBROT_STATE_CALCULATING)
    {
        Mandelbrot_CalculateBatch(&g_Mandelbrot);
    }
    
    /* 绘制界面 */
    if (s_ChangeFlag != 0)
    {
        if (g_Mandelbrot.state == MANDELBROT_STATE_DISPLAYING)
        {
            Mandelbrot_Draw(&g_Mandelbrot);
        }
        
        Mandelbrot_DrawInterface(&g_Mandelbrot);
        s_ChangeFlag = 0;
    }
    
    return param->userState;
}

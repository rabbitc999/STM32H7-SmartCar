#include "gui.h"

#include "store.h"
#include "file.h"
#include "car.h"
#include "cmd.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

#include "gui_guider.h"
#include "events_init.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"

/**
 * @brief LCD设备信息结构体实例
 * @details 初始化LCD设备的所有回调函数和参数，适配240x320分辨率的LCD屏幕
 */
GUI_DeviceInfo_T g_LCD_DeviceInfo = {
    .deviceInit = NULL,                                /* 设备初始化回调，此处为空 */
    .drawBufferCallback = GUI_LCD_DrawBufferAdapter,   /* 缓冲区绘制回调 */
    .drawMonoImageCallback = NULL,                     /* 单色图像绘制回调 */
    .drawPointCallback = GUI_LCD_DrawPointAdapter,     /* 点绘制回调 */
    .fillColorCallback = GUI_LCD_FillAdapter,          /* 区域填充回调 */
    .InitFlag = 1,                                     /* 设备初始化标志 */
    .fillMode = GUI_PAINTER_FILL_COLOR,                /* 覆盖绘图 */
    .swapFlag = 0,                                     /* 需要根据具体的LCD设置 */
    .tagInfo = NULL                                    /* 附加信息指针 */
};

extern LidarDataList_T g_LidarDataList;

// 此处为TFT显示屏的临时缓存
#define LCD_TFT_CACHE_WIDTH       800              // LCD_RGB的像素长度
#define LCD_TFT_CACHE_HEIGHT      480              // LCD_RGB的像素宽度
#define LCD_TFT_CACHE_MEM_ADDR    SDRAM_BANK_ADDR  // 缓存显存的起始地址
#define LCD_TFT_SHOW_MEM_ADDR     (SDRAM_BANK_ADDR + LCD_TFT_CACHE_WIDTH * LCD_TFT_CACHE_HEIGHT * 2)  // 缓存显存的起始地址

/**
 * @brief 菜单按键的基本操作函数 (用户实现)
 * @param baseUi 指向菜单设备的指针
 * @return None
 */
void GUI_MenuKeyBasicOperator(GUI_Device_T *baseUi)
{
    /* KEY_ENTER: 进入功能 */
    if (Key_IsAction(KEY_ENTER))
    {
        GUI_MenuEnterEvent(baseUi);
    }

    /* KEY_MODE: 单击点击退出功能(仅针对于值模式) */
    if (Key_IsClicked(KEY_MODE) && baseUi->valueFlag)
    {
        GUI_MenuExitEvent(baseUi);
    }

    /* KEY_UP: 向上操作功能 */
    if (Key_IsAction(KEY_UP))
    {
        if (baseUi->valueFlag)
        {
            GUI_MenuValueChangeEvent(baseUi, 1);
        }
        else
        {
            GUI_MenuItemChangeEvent(baseUi, -1);
        }
    }

    /* KEY_DOWN: 向下操作功能 */
    if (Key_IsAction(KEY_DOWN))
    {
        if (baseUi->valueFlag)
        {
            GUI_MenuValueChangeEvent(baseUi, -1);
        }
        else
        {
            GUI_MenuItemChangeEvent(baseUi, 1);
        }
    }
}

/**
 * @brief LCD点绘制适配器函数实现
 * @details 调用底层LCD驱动的点绘制函数
 *
 * @param deviceInfo 设备信息结构体指针
 * @param x 点的X坐标
 * @param y 点的Y坐标
 * @param color 点的颜色（32位RGB格式）
 */
void GUI_LCD_DrawPointAdapter(GUI_DeviceInfo_T *deviceInfo, uint16_t x, uint16_t y, uint32_t color)
{
    LCD_RGB_DrawPoint(x, y, color);
}

/**
 * @brief LCD区域填充适配器函数实现
 * @details 调用底层LCD驱动的区域填充函数
 *
 * @param deviceInfo 设备信息结构体指针
 * @param x 区域左上角X坐标
 * @param y 区域左上角Y坐标
 * @param Width 区域宽度
 * @param Height 区域高度
 * @param color 填充颜色
 */
void GUI_LCD_FillAdapter(GUI_DeviceInfo_T *deviceInfo, uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint32_t color)
{
    LCD_RGB_Fill(x, y, Width, Height, color);
}

/**
 * @brief LCD缓冲区绘制适配器函数实现
 * @details 调用底层LCD驱动的图像显示函数
 *
 * @param deviceInfo 设备信息结构体指针
 * @param x 图像左上角X坐标
 * @param y 图像左上角Y坐标
 * @param buffer 图像数据缓冲区
 * @param Width 图像宽度
 * @param Height 图像高度
 */
void GUI_LCD_DrawBufferAdapter(GUI_DeviceInfo_T *deviceInfo, uint16_t x, uint16_t y, const uint8_t *buffer, uint16_t Width, uint16_t Height)
{
    LCD_RGB_ShowImage(x, y, Width, Height, buffer);
}

/**
 * @brief 分配指定大小的内存空间
 * @param size 需要分配的内存大小
 * @return 分配的内存指针
 */
void *GUI_MenuMalloc(size_t size)
{
    return Memory_Malloc(MP_ROM_IN, size);
}

/**
 * @brief 释放内存
 * @param block 需要释放的内存块指针
 * @return None
 */
void GUI_MenuFree(void *block)
{
    UNUSED(block);
}

uint32_t GUI_GetTick(void)
{
    return HAL_GetTick();
}

uint32_t GUI_GetDiffMs(uint32_t current)
{
    return Timer_GetDiffMs(current);
}

/**
 * @brief 释放内存
 * @param block 需要释放的内存块指针
 * @return None
 */
uint32_t GUI_MenuGetMallocTotal(void)
{
    float total, used;
    Memory_GetInfo(MP_ROM_IN, &total, &used);
    return (uint32_t)(total * 1024);
}

/**
 * @brief 释放内存
 * @param block 需要释放的内存块指针
 * @return None
 */
uint32_t GUI_MenuGetMallocUsed(void)
{
    float total, used;
    Memory_GetInfo(MP_ROM_IN, &total, &used);
    return (uint32_t)(used * 1024);
}

/**
 * @brief 用户界面循环
 */
void GUI_Loop(void)
{
    /* 检测新华的龙脉的点击 */
    if (g_TouchInfo.flag && g_GUI_User.dragonClicked)
    {
        if (g_TouchInfo.x[0] > 360 && g_TouchInfo.x[0] <= 800)
        {
            Beep_Play(100, 400, 2);
        }
    }
        
    /* 绘制图像 */
    if (g_GUI_User.showPlotIndex == 1 && g_GUI_User.showPlotMotorPidIndex < CAR_MAX_INDEX)
    {
        GUI_CoordinateGraphAddData(&g_SlipGraph, g_Car.remote.slipAlpha, g_Car.remote.slipBeta, g_Car.remote.slipGamma);
        GUI_CoordinateGraphDraw(&g_SlipGraph);
    }
    if (g_GUI_User.showPlotIndex == 2)
    {
        GUI_CoordinateGraphAddData(&g_ImuGraph, g_IMU.Pitch, g_IMU.Roll, g_IMU.Yaw);
        GUI_CoordinateGraphDraw(&g_ImuGraph);
    }
    if (g_GUI_User.showPlotIndex == 3)
    {
        static float x = 0.0f;
        float sinx = sinf(x);
        float cosx = cosf(x);
        GUI_CoordinateGraphAddData(&g_DetailGraph, sinx, cosx);
        GUI_CoordinateGraphDraw(&g_DetailGraph);
        x += 0.1;
    }
    if (g_GUI_User.showPlotIndex == 4)
    {
        GUI_CoordinateGraphAddData(&g_CarGraph, g_Car.remote.actualSpeedX, g_Car.remote.actualSpeedT);
        GUI_CoordinateGraphDraw(&g_CarGraph);
    }
    if (g_GUI_User.showPlotIndex == 5)
    {
        GUI_CoordinateGraphAddData(&g_MotorMapperGraph, (double)g_Car.stopMotorSpeed[CAR_INDEX_M1], (double)g_Car.stopMotorEncoder[CAR_INDEX_M1], 
                                               (double)g_Car.stopMotorSpeed[CAR_INDEX_M2], (double)g_Car.stopMotorEncoder[CAR_INDEX_M2],
                                               (double)g_Car.stopMotorSpeed[CAR_INDEX_M3], (double)g_Car.stopMotorEncoder[CAR_INDEX_M3],
                                               (double)g_Car.stopMotorSpeed[CAR_INDEX_M4], (double)g_Car.stopMotorEncoder[CAR_INDEX_M4]);
        GUI_CoordinateGraphDraw(&g_MotorMapperGraph);
    }
    if (g_GUI_User.showPlotIndex == 6)
    {
        uint32_t maxRadius = g_Car.avoidance.obstacleDistanceThreshold;
        s_polarGraph.fixedBaseRadius = maxRadius + 100; 
        
        /* 添加激光雷达数据点 */
        if (g_LidarDataList.count <= PACKET_LIDAR_MAX_SAMPLES && g_LidarDataList.count > 0)
        {
            /* 清空原来的数据点 */
            GUI_PolarGraphClearPoints(&s_polarGraph);
            
            for (uint16_t i = 0; i < g_LidarDataList.count; i++)
            {
                GUI_PolarGraphAddPoint(&s_polarGraph, g_LidarDataList.buffer[i].angle + 90, g_LidarDataList.buffer[i].distance, GUI_MAGENTA);
            }
        }
        /* 绘制极坐标图 */
        GUI_PolarGraphDraw(&s_polarGraph);
    }

    /* 主界面运行 */
    GUI_MenuLoop(&g_GUI_User.device);
}

/**
 * @brief GUI初始化函数
 */
void GUI_Init(void)
{
    /* 初始化字库 */
    GUI_FontInitAll();
    GUI_LCD_SetShowFont(GUI_FONT_TYPE_GB2312);

    /* 设置菜单显示区域 */
    g_LCD_DeviceInfo.Width = 800;
    g_LCD_DeviceInfo.Height = 480;
    g_GUI_User.device.menuPainter.Width = 360;
    g_GUI_User.device.menuPainter.Height = 480;
    g_GUI_User.dragonClicked = 1;

    /* 菜单初始化 */
    GUI_MenuInit();
}

#define PROC(a, b) ((a) > (b) ? (a) : (int16_t)(((a) + 7 * (b)) / 8.0f))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/**
 * @brief   3x3块池化下采样：360×480 → 240×320
 *         自适应池化：高对比度区域用2x2最大值池化（保留细笔画）
 *                   平滑区域用双线性插值
 */
void LCD_TFT_ShowBuffer(void)
{
    const uint16_t SRC_W = 360;          // 源宽
    const uint16_t SRC_H = 480;          // 源高
    const uint16_t DEST_W = 240;         // 目标宽
    const uint16_t DEST_H = 320;         // 目标高

    const uint16_t BLOCK_W = 3;          // 源块宽度
    const uint16_t BLOCK_H = 3;          // 源块高度
    const uint16_t BLOCK_NUM_X = SRC_W / BLOCK_W;   // 120
    const uint16_t BLOCK_NUM_Y = SRC_H / BLOCK_H;   // 160

    // 亮度对比度阈值（0~63），大于此值判定为边缘/笔画区域
    const uint8_t CONTRAST_THRESHOLD = 30;

    uint16_t *src_buf  = (uint16_t *)LCD_TFT_CACHE_MEM_ADDR;
    uint16_t *dest_buf = (uint16_t *)LCD_TFT_SHOW_MEM_ADDR;

    // 遍历每个3x3源块
    for (uint16_t by = 0; by < BLOCK_NUM_Y; by++)
    {
        for (uint16_t bx = 0; bx < BLOCK_NUM_X; bx++)
        {
            const uint16_t base_x = bx * BLOCK_W;
            const uint16_t base_y = by * BLOCK_H;
            const uint16_t dest_base_x = bx * 2;
            const uint16_t dest_base_y = by * 2;

//            // ---- 计算当前3x3块内的亮度范围（判断是否高对比度） ----
//            uint8_t min_luma = 63, max_luma = 0;
//            for (uint8_t dy = 0; dy < 3; dy++)
//            {
//                for (uint8_t dx = 0; dx < 3; dx++)
//                {
//                    uint16_t c = src_buf[(base_x + dx) + (base_y + dy) * LCD_TFT_CACHE_WIDTH];
//                    uint8_t r = (c >> 11) & 0x1F;
//                    uint8_t g = (c >> 5)  & 0x3F;
//                    uint8_t b = c & 0x1F;
//                    uint8_t luma = (r * 2 + g * 5 + b) >> 3;  // 0~63
//                    if (luma < min_luma) min_luma = luma;
//                    if (luma > max_luma) max_luma = luma;
//                }
//            }
//            bool high_contrast = (max_luma - min_luma) > CONTRAST_THRESHOLD;

//            if (high_contrast)
//            {
                // ---------- 高对比度区域：2x2最大值池化（保留亮色笔画）----------
                // 定义四个2x2窗口在源块内的偏移
                // 窗口0: (0,0) (1,0) (0,1) (1,1)
                // 窗口1: (1,0) (2,0) (1,1) (2,1)
                // 窗口2: (0,1) (1,1) (0,2) (1,2)
                // 窗口3: (1,1) (2,1) (1,2) (2,2)
                const struct _windows {
                    uint8_t dx0, dy0, dx1, dy1, dx2, dy2, dx3, dy3;
                } windows[4] = {
                    {0,0, 1,0, 0,1, 1,1},
                    {1,0, 2,0, 1,1, 2,1},
                    {0,1, 1,1, 0,2, 1,2},
                    {1,1, 2,1, 1,2, 2,2}
                };

                for (uint8_t sub_y = 0; sub_y < 2; sub_y++)
                {
                    for (uint8_t sub_x = 0; sub_x < 2; sub_x++)
                    {
                        int idx = sub_y * 2 + sub_x;
                        const struct _windows w = windows[idx];
                        // 读取四个源像素，取最大值（RGB565直接比较大小即可，因为高位是R/G，但严格应转亮度比较）
                        // 为了保留亮色笔画，我们比较RGB565的数值大小（近似亮度，简单有效）
                        uint16_t p0 = src_buf[(base_x + w.dx0) + (base_y + w.dy0) * LCD_TFT_CACHE_WIDTH];
                        uint16_t p1 = src_buf[(base_x + w.dx1) + (base_y + w.dy1) * LCD_TFT_CACHE_WIDTH];
                        uint16_t p2 = src_buf[(base_x + w.dx2) + (base_y + w.dy2) * LCD_TFT_CACHE_WIDTH];
                        uint16_t p3 = src_buf[(base_x + w.dx3) + (base_y + w.dy3) * LCD_TFT_CACHE_WIDTH];
                        // 取最大值（认为笔画是亮色）。如果笔画是暗色，可改为取最小值
                        uint16_t max_pixel = p0;
                        if (p1 > max_pixel) max_pixel = p1;
                        if (p2 > max_pixel) max_pixel = p2;
                        if (p3 > max_pixel) max_pixel = p3;
                        uint16_t out_color = max_pixel;

                        // 大小端转换
                        dest_buf[(dest_base_x + sub_x) + (dest_base_y + sub_y) * DEST_W] =
                            (out_color >> 8) | (out_color << 8);
                    }
                }
//            }
//            else
//            {
//                // ---------- 平滑区域：双线性插值 ----------
//                for (uint8_t sub_y = 0; sub_y < 2; sub_y++)
//                {
//                    for (uint8_t sub_x = 0; sub_x < 2; sub_x++)
//                    {
//                        float src_in_block_x = 0.75f + sub_x * 1.5f;
//                        float src_in_block_y = 0.75f + sub_y * 1.5f;
//                        float src_x = base_x + src_in_block_x;
//                        float src_y = base_y + src_in_block_y;

//                        uint16_t x1 = (uint16_t)src_x;
//                        uint16_t y1 = (uint16_t)src_y;
//                        uint16_t x2 = (x1 < base_x + BLOCK_W - 1) ? (x1 + 1) : x1;
//                        uint16_t y2 = (y1 < base_y + BLOCK_H - 1) ? (y1 + 1) : y1;

//                        float dx = src_x - x1;
//                        float dy = src_y - y1;

//                        uint16_t c11 = src_buf[x1 + y1 * LCD_TFT_CACHE_WIDTH];
//                        uint16_t c12 = src_buf[x2 + y1 * LCD_TFT_CACHE_WIDTH];
//                        uint16_t c21 = src_buf[x1 + y2 * LCD_TFT_CACHE_WIDTH];
//                        uint16_t c22 = src_buf[x2 + y2 * LCD_TFT_CACHE_WIDTH];

//                        float r = (1-dx)*(1-dy)*((c11>>11)&0x1F) + dx*(1-dy)*((c12>>11)&0x1F) +
//                                  (1-dx)*dy*((c21>>11)&0x1F) + dx*dy*((c22>>11)&0x1F);
//                        float g = (1-dx)*(1-dy)*((c11>>5)&0x3F) + dx*(1-dy)*((c12>>5)&0x3F) +
//                                  (1-dx)*dy*((c21>>5)&0x3F) + dx*dy*((c22>>5)&0x3F);
//                        float b = (1-dx)*(1-dy)*(c11&0x1F) + dx*(1-dy)*(c12&0x1F) +
//                                  (1-dx)*dy*(c21&0x1F) + dx*dy*(c22&0x1F);

//                        uint16_t out_color = (((uint16_t)(r + 0.5f) & 0x1F) << 11) |
//                                             (((uint16_t)(g + 0.5f) & 0x3F) << 5)  |
//                                              ((uint16_t)(b + 0.5f) & 0x1F);

//                        dest_buf[(dest_base_x + sub_x) + (dest_base_y + sub_y) * DEST_W] =
//                            (out_color >> 8) | (out_color << 8);
//                    }
//                }
//            }
        }
    }

    LCD_ShowImage(0, 0, DEST_W, DEST_H, (const uint8_t *)dest_buf);
}

/* --- UI 驱动实现 --- */
typedef struct __UI_Driver_T {
    void (*Init)(void);   // 初始化函数指针
    void (*Loop)(void);   // 主循环函数指针
} UI_Driver_T;

/* --- 新 UI 驱动实现 --- */
void NewUi_Init(void) {
    lv_init();
    lv_port_disp_init();
    lv_port_indev_init();
    setup_ui(&guider_ui);
    events_init(&guider_ui);
}

static const UI_Driver_T s_NewUI_Driver = {
    .Init = NewUi_Init,
    .Loop = (void (*)(void))lv_task_handler
};

/* --- 旧 UI 驱动实现 --- */
static const UI_Driver_T s_OldUI_Driver = {
    .Init = GUI_Init,
    .Loop = GUI_Loop
};

void GUI_Task(void *pvParameters)
{
    const UI_Driver_T *current_ui = NULL;
    uint8_t counter = 0;

    // 1. 动态选择 UI 驱动
    if (g_ParamData.gui_useNewUI && !g_LCD.TftFlag)
    {
        current_ui = &s_NewUI_Driver;
    }
    else
    {
        current_ui = &s_OldUI_Driver;
    }

    // 2. 统一初始化
    if (current_ui != NULL && current_ui->Init != NULL)
    {
        current_ui->Init();
    }

    // 3. 统一主循环
    while (1)
    {
        /* 公共逻辑：触摸扫描 */
        Touch_Scan();

        /* 公共逻辑：LED 心跳 */
        if (++counter >= 10)
        {
            LED1_Turn();
            counter = 0;
        }

        /* 差异化逻辑：执行当前 UI 的主循环 */
        if (current_ui != NULL && current_ui->Loop != NULL)\
        {
            current_ui->Loop();
        }
        
        /* TFT屏幕直接输出缓冲区数据 */
        if (g_LCD.TftFlag)
        {
            LCD_TFT_ShowBuffer();
        }

        vTaskDelay(10);
    }
}

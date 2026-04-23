#include "gui_user_text_viewer.h"
#include "gui.h"

#include "file.h"

#include "bsp_system.h"
#include <string.h>
#include <stdlib.h>

/* 静态全局变量 */
static TextViewer_T s_TextViewer; /* 文本显示器实例 */
static GUI_Device_T *currentDevice;
static GUI_DeviceInfo_T s_MemDevice = { 0 };
static uint16_t *s_drawBuffer, s_drawWidth, s_drawHeight;

/* 外部函数 */
uint16_t FileBrowser_Function(GUI_FuncItem_T* sender, GUI_MenuParam_T *param);

/**
 * @brief 内存设备绘制点回调函数
 * @param deviceInfo 设备信息结构体指针
 * @param x 目标点X坐标
 * @param y 目标点Y坐标
 * @param color 绘制颜色值
 * @note 将点绘制到内存图形缓冲区，自动进行边界检查
 */
static void memDeviceDrawPoint(GUI_DeviceInfo_T *deviceInfo, uint16_t x, uint16_t y, uint32_t color)
{
    if (x < s_drawWidth && y < s_drawHeight)
    {
        s_drawBuffer[y * s_drawWidth + x] = g_LCD_DeviceInfo.swapFlag ? (uint16_t)GUI_SwapBytes(color) : (uint16_t)(color);
    }
}

/**
 * @brief 内存设备区域填充回调函数
 * @param deviceInfo 设备信息结构体指针
 * @param x 起始X坐标
 * @param y 起始Y坐标
 * @param Width 填充区域宽度
 * @param Height 填充区域高度
 * @param color 填充颜色值
 * @note 自动裁剪填充区域至缓冲区边界内
 */
static void memDeviceFillColor(GUI_DeviceInfo_T *deviceInfo, uint16_t x, uint16_t y, uint16_t Width, uint16_t Height, uint32_t color)
{
    uint16_t i, j;

    /* 限制在缓冲区范围内 */
    if (x >= s_drawWidth || y >= s_drawHeight) return;
    if (x + Width > s_drawWidth) Width = s_drawWidth - x;
    if (y + Height > s_drawHeight) Height = s_drawHeight - y;

    for (j = y; j < y + Height; j++)
    {
        for (i = x; i < x + Width; i++)
        {
            s_drawBuffer[j * s_drawWidth + i] = g_LCD_DeviceInfo.swapFlag ? (uint16_t)GUI_SwapBytes(color) : (uint16_t)(color);
        }
    }
}

/**
 * @brief 清空图形缓冲区
 * @param graph 图形对象指针
 */
static void TextViewer_ClearDrawBuffer(void)
{
    GUI_BasePainter_Fill(&s_MemDevice, 0, 0, s_drawWidth, s_drawHeight, GUI_BLACK);
}

/**
 * @brief 获取文本浏览器示例
 * @return 文本浏览器示例指针
 */
TextViewer_T *TextViewer_GetInstance(void)
{
    return &s_TextViewer;
}

/**
 * @brief 获取字符显示宽度（GB2312编码）
 * @param text 文本指针
 * @param remaining 剩余字节数
 * @return 字符宽度（字节数）
 */
static uint8_t TextViewer_GetCharWidth(const char *text, uint32_t remaining)
{
    if (remaining == 0) return 0;
    
    uint8_t c = (uint8_t)text[0];
    
    if (c < 0x80)
    {
        /* ASCII字符 */
        return 1;
    }
    else if (remaining >= 2 && (c >= 0xA1 && c <= 0xF7))
    {
        /* GB2312中文字符 */
        return 2;
    }
    else
    {
        /* 无效字符，当作单字节处理 */
        return 1;
    }
}

/**
 * @brief 初始化文本显示器
 * @param viewer 文本显示器实例
 * @param config 配置参数
 */
void TextViewer_Init(TextViewer_T* viewer, const TextViewerConfig_T* config)
{
    if (viewer == NULL || config == NULL)
    {
        return;
    }

    /* 释放旧资源 */
    if (viewer->previewBuffer != NULL)
    {
        Memory_Free(MP_RAM_EX, viewer->previewBuffer);
        viewer->previewBuffer = NULL;
    }

    /* 复制配置 */
    Memory_Copy(&viewer->config, config, sizeof(TextViewerConfig_T));

    /* 初始化状态 */
    viewer->previewBuffer = NULL;
    viewer->previewSize = 0;
    viewer->previewScrollY = 0;
    viewer->fileName[0] = '\0';
    viewer->statusMessage[0] = '\0';
    viewer->state = TEXT_VIEWER_IDLE;
    viewer->InitFlag = 0;

    /* 初始化绘制控制标志 */
    viewer->needRedrawStatic = 1;
    viewer->needRedrawDynamic = 1;
    viewer->needRedrawScrollBar = 1;
    viewer->lastState = TEXT_VIEWER_IDLE;
    viewer->lastPreviewScrollY = 0;
    
    /* 初始化绘图缓冲区 */
    s_drawWidth = 355;
    s_drawHeight = 450 - s_TextViewer.config.titleHeight - s_TextViewer.config.statusBarHeight;
    s_drawBuffer = (uint16_t *)Memory_Malloc(MP_RAM_EX, s_drawWidth * s_drawHeight * sizeof(uint16_t));
    GUI_BasePainter_Fill(&s_MemDevice, 0, 0, s_drawWidth, s_drawHeight, GUI_BLACK);
    
    /* 初始化静态内存设备 */
    s_MemDevice.drawPointCallback = memDeviceDrawPoint;
    s_MemDevice.fillColorCallback = memDeviceFillColor;
    s_MemDevice.Width = s_drawWidth;
    s_MemDevice.Height = s_drawHeight;
    s_MemDevice.showFont = &g_GUI_FontGB2312_24;  /* 使用图表指定的字体 */
    s_MemDevice.fillMode = GUI_PAINTER_FILL_COLOR;
}

/**
 * @brief 释放文本显示器资源
 * @param viewer 文本显示器实例
 */
void TextViewer_Deinit(TextViewer_T* viewer)
{
    if (viewer == NULL)
    {
        return;
    }

    /* 释放预览缓冲区 */
    if (viewer->previewBuffer != NULL)
    {
        Memory_Free(MP_RAM_EX, viewer->previewBuffer);
        viewer->previewBuffer = NULL;
        viewer->previewSize = 0;
    }

    /* 释放绘图缓冲区 */
    if (s_drawBuffer != NULL)
    {
        Memory_Free(MP_RAM_EX, s_drawBuffer);
        s_drawBuffer = NULL;
    }

    /* 重置所有状态标志 */
    viewer->InitFlag = 0;
    viewer->state = TEXT_VIEWER_IDLE;
    viewer->previewScrollY = 0;
    viewer->needRedrawStatic = 0;
    viewer->needRedrawDynamic = 0;
    viewer->needRedrawScrollBar = 0;
}

/**
 * @brief 加载文本文件
 * @param viewer 文本显示器实例
 * @param filePath 文件路径
 * @return 1:成功 0:失败
 */
uint8_t TextViewer_LoadFile(TextViewer_T* viewer, const char* filePath)
{
    if (viewer == NULL || filePath == NULL)
    {
        return 0;
    }

    /* 释放旧的预览缓冲区 */
    if (viewer->previewBuffer != NULL)
    {
        Memory_Free(MP_RAM_EX, viewer->previewBuffer);
        viewer->previewBuffer = NULL;
        viewer->previewSize = 0;
    }

    /* 读取文件内容 */
    viewer->previewSize = FatFS_ReadFileAll(MP_RAM_EX, filePath, &viewer->previewBuffer);
    if (viewer->previewSize > 0)
    {
        /* 提取文件名 */
        const char* fileName = strrchr(filePath, '/');
        if (fileName == NULL)
        {
            fileName = strrchr(filePath, '\\');
        }
        if (fileName == NULL)
        {
            fileName = filePath;
        }
        else
        {
            fileName++; /* 跳过路径分隔符 */
        }
        strncpy(viewer->fileName, fileName, sizeof(viewer->fileName) - 1);
        viewer->fileName[sizeof(viewer->fileName) - 1] = '\0';

        /* 假设为GB2312个数 */
        snprintf(viewer->statusMessage, sizeof(viewer->statusMessage), "预览模式 (%u 字节)", viewer->previewSize);
        
        /* 设置显示状态 */
        viewer->state = TEXT_VIEWER_VIEWING;
        viewer->previewScrollY = 0;
        viewer->InitFlag = 1;

        /* 设置重绘标志 */
        viewer->needRedrawStatic = 1;
        viewer->needRedrawDynamic = 1;
        viewer->needRedrawScrollBar = 1;

        return 1;
    }
    else
    {
        /* 读取失败 */
        viewer->state = TEXT_VIEWER_ERROR;
        snprintf(viewer->statusMessage, sizeof(viewer->statusMessage), "无法读取文件: %s", viewer->fileName);
        return 0;
    }
}

/**
 * @brief 处理按键输入
 * @param viewer 文本显示器实例
 */
void TextViewer_HandleKeyInput(TextViewer_T* viewer)
{
    if (viewer == NULL)
    {
        return;
    }

    switch (viewer->state)
    {
    case TEXT_VIEWER_VIEWING:
    {
        if (Key_IsAction(KEY_UP))
        {
            if (viewer->previewScrollY >= 24)
            {
                viewer->previewScrollY -= 24;
                viewer->needRedrawDynamic = 1;
                viewer->needRedrawScrollBar = 1;
            }
        }
        if (Key_IsAction(KEY_DOWN))
        {
            viewer->previewScrollY += 24;
            viewer->needRedrawDynamic = 1;
            viewer->needRedrawScrollBar = 1;
        }
        break;
    }
    default:
        break;
    }
    
    if (Key_IsAction(KEY_ENTER) || Key_IsAction(KEY_MODE))
    {
        viewer->state = TEXT_VIEWER_IDLE;
        viewer->needRedrawStatic = 1;
        viewer->needRedrawDynamic = 1;
        snprintf(viewer->statusMessage, sizeof(viewer->statusMessage), "已退出预览");
        TextViewer_Deinit(viewer);
        GUI_ExitPage(currentDevice);
    }
}

/**
 * @brief 绘制文本预览
 * @param viewer 文本显示器实例
 */
void TextViewer_DrawTextPreview(TextViewer_T* viewer)
{
    if (viewer == NULL || viewer->previewBuffer == NULL)
    {
        return;
    }

    uint16_t StartY = viewer->config.titleHeight + 30;
    uint16_t availableHeight = 480 - viewer->config.titleHeight - viewer->config.statusBarHeight;
    uint16_t lineHeight = 24; /* 字体高度 */
    uint16_t maxLines = availableHeight / lineHeight;
    uint16_t charWidth = 12; /* 字体宽度 */
    
    /* 预留滚动条空间，避免内容被遮挡 */
    uint16_t maxCharsPerLine = (360 - 5) / charWidth; /* 减去滚动条宽度 */

    /* 清除预览区域（不包括滚动条区域） */
    TextViewer_ClearDrawBuffer();

    /* 计算显示的起始行 */
    uint16_t startLine = viewer->previewScrollY / lineHeight;
    uint16_t currentY = viewer->previewScrollY % lineHeight;

    /* 逐行绘制文本 */
    char *textPtr = (char *)viewer->previewBuffer;
    uint16_t currentLine = 0;
    uint16_t displayWidthInLine = 0; /* 改为显示宽度计数 */
    char lineBuffer[256]; /* 行缓冲区 */
    uint16_t lineBufferPos = 0;
    uint32_t remaining = viewer->previewSize;
    
    /* 自动换行判断 */
    while (remaining > 0 && *textPtr != '\0' && currentLine < startLine + maxLines)
    {
        char c = *textPtr;
        
        if (c == '\n')
        {
            /* 自然换行：处理当前行并添加红色提示 */
            if (lineBufferPos > 0)
            {
                lineBuffer[lineBufferPos] = '\0';
                if (currentLine >= startLine)
                {
                    /* 先正常显示整行文字 */
                    GUI_BasePainter_ShowString(&s_MemDevice, 0, currentY, lineBuffer, GUI_WHITE, GUI_BLACK);
                    
                    /* 找到最后一个字符并用灰色背景覆盖 */
                    char *lastChar = lineBuffer + String_GetLength(lineBuffer, maxCharsPerLine) - 1;
                    uint8_t lastCharBytes = 1;
                    
                    /* 检查是否是中文字符 */
                    if (*lastChar & 0x80)
                    {
                        /* 中文字符，往前找第一个字节 */
                        lastChar--;
                        lastCharBytes++;
                    }
                    
                    /* 计算最后一个字符的起始位置 */
                    uint16_t lastCharDisplayWidth = (lastCharBytes > 1) ? 2 : 1;
                    uint16_t lastCharX = (displayWidthInLine - lastCharDisplayWidth) * 12;
                    
                    /* 用灰色色背景重新显示最后一个字符 */
                    GUI_BasePainter_ShowString(&s_MemDevice, lastCharX, currentY, lastChar, GUI_WHITE, GUI_GRAY);
                    
                    currentY += lineHeight;
                }
                currentLine++;
                lineBufferPos = 0;
                displayWidthInLine = 0;
            }
            textPtr++;
            remaining--;
        }
        else if (c != '\r')
        {
            /* 先检查是否是段首空格 */
            if (lineBufferPos == 0 && (c == ' ' || c == '\t'))
            {
                /* 跳过所有连续的段首空格 */
                while (remaining > 0 && (*textPtr == ' ' || *textPtr == '\t'))
                {
                    textPtr++;
                    remaining--;
                }
                continue; /* 跳过后重新开始循环 */
            }
            
            /* 获取字符信息 */
            uint8_t charBytes = TextViewer_GetCharWidth(textPtr, remaining);
            uint8_t charDisplayWidth = (charBytes > 1) ? 2 : 1;
            
            /* 检查是否需要自动换行 */
            if (displayWidthInLine + charDisplayWidth > maxCharsPerLine)
            {
                /* 自动换行：先输出当前行 */
                if (lineBufferPos > 0)
                {
                    lineBuffer[lineBufferPos] = '\0';
                    if (currentLine >= startLine)
                    {
                        GUI_BasePainter_ShowString(&s_MemDevice, 0, currentY, lineBuffer, GUI_WHITE, GUI_BLACK);
                        currentY += lineHeight;
                    }
                    currentLine++;
                    lineBufferPos = 0;
                    displayWidthInLine = 0;
                }
            }
            
            /* 添加字符到行缓冲区 */
            if (lineBufferPos + charBytes < sizeof(lineBuffer) - 1)
            {
                for (uint8_t i = 0; i < charBytes; i++)
                {
                    lineBuffer[lineBufferPos++] = textPtr[i];
                }
                displayWidthInLine += charDisplayWidth;
            }
            
            textPtr += charBytes;
            remaining -= charBytes;
        }
        else
        {
            textPtr++; /* 跳过回车符 */
            remaining--;
        }
    }
    
    /* 处理最后一行 */
    if (lineBufferPos > 0 && currentLine >= startLine && currentLine < startLine + maxLines)
    {
        lineBuffer[lineBufferPos] = '\0';
        GUI_BasePainter_ShowString(&s_MemDevice, 0, currentY, lineBuffer, GUI_WHITE, GUI_BLACK);
    }
    
    /* 同步到LCD显示 */
    GUI_LCD_DrawBuffer(0, StartY, s_drawWidth, s_drawHeight, s_drawBuffer);
}

/**
 * @brief 绘制静态内容（标题栏、状态栏背景等）
 * @param viewer 文本显示器实例
 */
static void TextViewer_DrawStaticContent(TextViewer_T* viewer)
{
    if (viewer == NULL || !viewer->needRedrawStatic)
    {
        return;
    }

    /* 绘制标题栏背景 */
    GUI_LCD_FillColor(0, 0, 360, viewer->config.titleHeight, GUI_BLUE);

    /* 绘制状态栏背景 */
    uint16_t statusBarY = 480 - viewer->config.statusBarHeight;
    GUI_LCD_FillColor(0, statusBarY, 360, viewer->config.statusBarHeight, GUI_GRAY);

    /* 根据状态绘制标题 */
    switch (viewer->state)
    {
    case TEXT_VIEWER_VIEWING:
        GUI_LCD_ShowString(0, 3, "文件预览", GUI_WHITE, GUI_BLUE);
        break;
    case TEXT_VIEWER_ERROR:
        GUI_LCD_ShowString(0, 3, "错误", GUI_WHITE, GUI_RED);
        break;
    default:
        break;
    }

    /* 绘制操作提示 */
    statusBarY = 480 - viewer->config.statusBarHeight;
    if (viewer->state == TEXT_VIEWER_VIEWING)
    {
        GUI_LCD_ShowString(0, statusBarY + 33, "上下:滚动 确定:返回", GUI_WHITE, GUI_GRAY);
    }

    viewer->needRedrawStatic = 0;
}

/**
 * @brief 绘制滚动条
 * @param viewer 文本显示器实例
 */
static void TextViewer_DrawScrollBar(TextViewer_T* viewer)
{
    if (viewer == NULL || !viewer->needRedrawScrollBar)
    {
        return;
    }

    uint16_t StartY = viewer->config.titleHeight;
    uint16_t availableHeight = 480 - StartY - viewer->config.statusBarHeight;

    if (viewer->state == TEXT_VIEWER_VIEWING && viewer->previewSize > 0)
    {
        uint16_t lineHeight = 24;
        uint16_t charWidth = 12;
        uint16_t maxCharsPerLine = (360 - 5) / charWidth; /* 减去滚动条宽度 */
        
        /* 计算总行数（考虑GB2312编码和换行） */
        uint32_t totalLines = 0;
        char *textPtr = (char *)viewer->previewBuffer;
        uint32_t remaining = viewer->previewSize;
        uint16_t charsInCurrentLine = 0;
        
        while (remaining > 0 && *textPtr != '\0')
        {
            if (*textPtr == '\n')
            {
                /* 遇到换行符，增加行数 */
                totalLines++;
                charsInCurrentLine = 0;
                textPtr++;
                remaining--;
            }
            else if (*textPtr == '\r')
            {
                /* 跳过回车符 */
                textPtr++;
                remaining--;
            }
            else
            {
                /* 获取字符宽度 */
                uint8_t charBytes = TextViewer_GetCharWidth(textPtr, remaining);
                
                /* 增加当前行的字符数 */
                charsInCurrentLine++;
                
                /* 检查是否超出每行最大字符数（自动换行） */
                if (charsInCurrentLine > maxCharsPerLine)
                {
                    totalLines++;
                    charsInCurrentLine = 1; /* 当前字符算到下一行 */
                }
                
                textPtr += charBytes;
                remaining -= charBytes;
            }
        }
        
        /* 最后一行如果没有换行符也要计算 */
        if (charsInCurrentLine > 0)
            totalLines++;
        
        /* 如果没有内容，至少算一行 */
        if (totalLines == 0)
            totalLines = 1;
        
        uint16_t totalHeight = totalLines * lineHeight;
        uint16_t scrollBarHeight = (availableHeight * availableHeight) / totalHeight;
        uint16_t scrollBarPos = (viewer->previewScrollY * availableHeight) / totalHeight;

        /* 确保滚动条高度不小于最小值 */
        if (scrollBarHeight < 5) 
            scrollBarHeight = 5;
        
        /* 确保滚动条不超出显示区域 */
        if (scrollBarPos + scrollBarHeight > availableHeight)
            scrollBarPos = availableHeight - scrollBarHeight;

        /* 清除旧滚动条 */
        GUI_LCD_FillColor(355, StartY, 5, availableHeight, GUI_GRAY);
        /* 绘制新滚动条 */
        GUI_LCD_FillColor(355, StartY + scrollBarPos, 5, scrollBarHeight, GUI_WHITE);
    }
    else
    {
        /* 没有滚动条时清除滚动条区域 */
        GUI_LCD_FillColor(355, StartY, 5, availableHeight, GUI_BLACK);
    }

    viewer->needRedrawScrollBar = 0;
}

/**
 * @brief 绘制预览模式的动态内容
 * @param viewer 文本显示器实例
 */
static void TextViewer_DrawViewingDynamic(TextViewer_T* viewer)
{
    if (viewer == NULL)
    {
        return;
    }

    /* 绘制文件信息 */
    GUI_LCD_ShowString(0, viewer->config.titleHeight + 3, viewer->fileName, GUI_YELLOW, GUI_BLACK);

    /* 绘制预览内容 */
    TextViewer_DrawTextPreview(viewer);
}

/**
 * @brief 绘制状态消息
 * @param viewer 文本显示器实例
 */
static void TextViewer_DrawStatusMessage(TextViewer_T* viewer)
{
    if (viewer == NULL)
    {
        return;
    }

    uint16_t statusBarY = 480 - viewer->config.statusBarHeight;
    GUI_LCD_ShowString(0, statusBarY + 3, viewer->statusMessage, GUI_WHITE, GUI_GRAY);
}

/**
 * @brief 绘制文本显示器
 * @param viewer 文本显示器实例
 */
void TextViewer_Draw(TextViewer_T* viewer)
{
    if (viewer == NULL)
    {
        return;
    }

    /* 只有在需要重绘时才执行绘制操作 */
    if (!viewer->needRedrawStatic && !viewer->needRedrawDynamic && !viewer->needRedrawScrollBar)
    {
        return;
    }

    /* 检查状态变化 */
    if (viewer->state != viewer->lastState)
    {
        viewer->needRedrawStatic = 1;
        viewer->needRedrawDynamic = 1;
        viewer->lastState = viewer->state;

        /* 状态变化时清除相关区域 */
        if (viewer->state == TEXT_VIEWER_VIEWING)
        {
            uint16_t StartY = viewer->config.titleHeight + 20;
            uint16_t availableHeight = 480 - StartY - viewer->config.statusBarHeight;
            GUI_LCD_FillColor(0, StartY, 360, availableHeight, GUI_BLACK);
        }
    }

    /* 按需绘制 */
    if (viewer->needRedrawStatic)
    {
        TextViewer_DrawStaticContent(viewer);
    }

    if (viewer->needRedrawDynamic)
    {
        switch (viewer->state)
        {
        case TEXT_VIEWER_VIEWING:
            TextViewer_DrawViewingDynamic(viewer);
            break;
        case TEXT_VIEWER_ERROR:
            GUI_LCD_ShowString(0, 153, viewer->statusMessage, GUI_RED, GUI_BLACK);
            break;
        default:
            break;
        }
        viewer->needRedrawDynamic = 0;
    }

    TextViewer_DrawScrollBar(viewer);
    TextViewer_DrawStatusMessage(viewer);
}

/**
 * @brief 文本显示器主函数
 * @param sender 事件发送者
 * @param key 按键值
 * @param state 当前状态
 * @param InitFlag 初始化标志
 * @return 下一个状态
 */
uint16_t TextViewer_Function(GUI_FuncItem_T* sender, GUI_MenuParam_T *param)
{
    /* 首次进入时初始化 */
    if (param->InitFlag != 0)
    {
        GUI_LCD_FillColor(0, 0, 360, 480, GUI_BLACK);
        Key_ClearAll();
        currentDevice = param->baseUI;
        return 1;
    }
    
    /* 绘制界面 */
    TextViewer_Draw(&s_TextViewer);

    /* 按下事件 */
    TextViewer_HandleKeyInput(&s_TextViewer);

    return param->userState;
}

#include "gui.h"
#include "gui_user_text_viewer.h"
#include "gui_user_lua.h"

#include <string.h>
#include <stdlib.h>

#include "bsp_system.h"
#include "lua_task.h"
#include "file.h"
#include "car.h"
#include "store.h"

/* 外部函数 */
uint16_t Main_Run(GUI_FuncItem_T *sender, GUI_MenuParam_T *param);

/* Lua运行器全局变量 */
extern volatile LuaGuiModeState_t g_LuaRunState; /* Lua运行状态 */

/* Lua运行器相关局部变量 */
static FileSelector_T s_FileSelector; /* 文件选择器 */
static char s_ErrorMsg[128];          /* Lua错误信息 */
static uint8_t s_InitFlag = 0;
static GUI_Device_T *s_MenuUi; /* 文件选择器 */
extern SemaphoreHandle_t xLuaSemaphore;

void LuaRunner_FinishRun(void)
{
    GUI_LCD_SetFillMode(GUI_PAINTER_FILL_COLOR);
    GUI_LCD_SetShowFont(GUI_FONT_TYPE_GB2312);
    Car_Stop();
    Beep_Play(100, 150, 3);
    
    if (g_LuaRunState == LUA_MODE_STOP)
    {
        g_LuaRunState = LUA_MODE_IDLE;
        GUI_LCD_FillColor(COL(0), ROW(0), MENU_AREA_WIDTH, GUI_SCREEN_HEIGHT, GUI_BLACK);
        /* 龙脉图像已删除（小屏无空间） */
        GUI_LCD_ShowString(COL(0), ROW(4) + 3, "用户停止运行Lua程序!", GUI_YELLOW, GUI_BLACK);
    }
    else if (g_LuaRunState == LUA_MODE_ERROR)
    {
        GUI_LCD_FillColor(COL(0), ROW(0), MENU_AREA_WIDTH, GUI_SCREEN_HEIGHT, GUI_BLACK);
        /* 龙脉图像已删除 */
        GUI_LCD_ShowString(COL(0), ROW(4) + 3, "运行出错!", GUI_RED, GUI_BLACK);
        const char *errorMsg = Lua_GetLastError();
        if (errorMsg != NULL)
        {
            GUI_LCD_PrintfBlock(COL(0), ROW(5) + 10, MENU_AREA_WIDTH, 120, GUI_YELLOW, GUI_BLACK, "错误：\n%s", errorMsg);
        }
    }
    else
    {
        g_LuaRunState = LUA_MODE_IDLE;
        GUI_LCD_FillColor(COL(0), ROW(0), MENU_AREA_WIDTH, GUI_SCREEN_HEIGHT, GUI_BLACK);
        /* 龙脉图像已删除 */
        GUI_LCD_ShowString(COL(0), ROW(0) + 3, "Lua脚本运行完成", GUI_WHITE, GUI_BLUE);
        GUI_LCD_ShowString(COL(5), ROW(2) + 3, "完成", GUI_YELLOW, GUI_BLACK);
        GUI_LCD_ShowString(COL(0), ROW(10) + 3, "任意键:退出", GUI_WHITE, GUI_BLACK);
    }
}

/**
 * @brief 检查并执行自启动脚本
 */
void LuaRunner_CheckAndRunAutoBoot(void)
{
    /* 检查是否启用了自启动 */
    if (g_ParamData.lua_autoBootEnabled && strlen(g_ParamData.lua_autoBootPath) > 0)
    {
        /* 检查文件是否存在 */
        if (FatFS_GetFileSize(g_ParamData.lua_autoBootPath) > 0)
        {
            /* 显示自启动信息 */
            GUI_LCD_FillColor(COL(0), ROW(0), MENU_AREA_WIDTH, GUI_SCREEN_HEIGHT, GUI_BLACK);
            
            /* 直接执行自启动脚本 */
            LuaRunner_Start(g_ParamData.lua_autoBootPath);
            LuaRunner_ExecuteFile(g_ParamData.lua_autoBootPath);
            
            /* 使用延时是为了显示运行结果 */
            vTaskDelay(3000);
            
            /* 清理状态 */
            g_LuaRunState = LUA_MODE_IDLE;
        }
        else
        {
            memset(g_ParamData.lua_autoBootPath, 0, sizeof(g_ParamData.lua_autoBootPath));
            g_ParamData.lua_autoBootEnabled = 0;
            Param_Save(0);
        }
    }
}

/**
 * @brief 初始化Lua解释器
 */
void LuaRunner_Init(void)
{
    /* 配置文件选择器（小屏适配） */
    FileSelectorConfig_T config = {
        .directoryPath = "0:/lua",
        .filePattern = "*.lua",
        .maxDisplayItems = 5,      /* 小屏每页5个 */
        .itemHeight = 28,
        .StartY = 60,
        .titleHeight = TITLE_HEIGHT,
        .hintHeight = 80,
        .showTitle = "Lua程序文件选择器"
    };

    /* 初始化文件选择器 */
    FileSelector_Init(&s_FileSelector, &config);

    if (FileSelector_GetState(&s_FileSelector) == FILE_SELECTOR_SELECTING)
    {
        g_LuaRunState = LUA_MODE_SELECTING;
        s_InitFlag = 1;
    }
    else
    {
        g_LuaRunState = LUA_MODE_ERROR;
        snprintf(s_ErrorMsg, sizeof(s_ErrorMsg), "初始化文件选择器失败");
    }
}

/**
 * @brief 释放Lua运行器资源
 */
void LuaRunner_Deinit(void)
{
    FileSelector_Deinit(&s_FileSelector);
    LuaRunner_Stop();
    s_InitFlag = 0;
}

/**
 * @brief 预览Lua文件
 */
void LuaRunner_PreviewFile(const char *fileName)
{
    if (fileName == NULL)
    {
        GUI_LCD_ShowString(COL(0), ROW(2) + 3, "文件路径无效!", GUI_YELLOW, GUI_BLACK);
        g_LuaRunState = LUA_MODE_ERROR;
        return;
    }

    /* 切换到文本查看器 */
    GUI_EnterPage(s_MenuUi, TextViewer_Function);
    
    /* 配置文本显示器（小屏适配） */
    TextViewer_T *instance = TextViewer_GetInstance();
    TextViewerConfig_T config = {
        .StartY = 60,
        .titleHeight = TITLE_HEIGHT,
        .statusBarHeight = 50,
        .showTitle = "Lua代码预览"
    };
    TextViewer_Init(instance, &config);
    TextViewer_LoadFile(instance, fileName);
}

/**
 * @brief 绘制选择菜单
 */
void LuaRunner_DrawSelectMenu(uint8_t selectedOption, const char *fileName)
{
    GUI_LCD_FillColor(COL(0), ROW(0), MENU_AREA_WIDTH, GUI_SCREEN_HEIGHT, GUI_BLACK);
    GUI_LCD_FillColor(COL(0), ROW(0), MENU_AREA_WIDTH, TITLE_HEIGHT, GUI_BLUE);
    GUI_LCD_ShowString(COL(0), ROW(0) + 3, "Lua文件操作", GUI_WHITE, GUI_BLUE);
    GUI_LCD_ShowString(COL(0), ROW(2) + 3, "当前文件:", GUI_WHITE, GUI_BLACK);
    GUI_LCD_ShowString(COL(0), ROW(3) + 3, fileName, GUI_YELLOW, GUI_BLACK);
    GUI_LCD_ShowString(COL(0), ROW(5) + 3, "请选择操作:", GUI_CYAN, GUI_BLACK);

    /* ===== 四个选项（ROW 6~9） ===== */
    /* 取消自启动选项 */
    if (selectedOption == LUA_SELECT_MENU_CANCEL_AUTO)
    {
        GUI_LCD_FillColor(COL(0), ROW(6) + 10, MENU_AREA_WIDTH, 28, GUI_WHITE);
        GUI_LCD_ShowString(COL(0), ROW(6) + 13, "取消自启动", GUI_BLACK, GUI_WHITE);
    }
    else
    {
        GUI_LCD_ShowString(COL(0), ROW(6) + 13, "取消自启动", GUI_WHITE, GUI_BLACK);
    }

    /* 设置自启动选项 */
    if (selectedOption == LUA_SELECT_MENU_SET_AUTO)
    {
        GUI_LCD_FillColor(COL(0), ROW(7) + 10, MENU_AREA_WIDTH, 28, GUI_WHITE);
        GUI_LCD_ShowString(COL(0), ROW(7) + 13, "设为自启动", GUI_BLACK, GUI_WHITE);
    }
    else
    {
        GUI_LCD_ShowString(COL(0), ROW(7) + 13, "设为自启动", GUI_WHITE, GUI_BLACK);
    }

    /* 预览选项 */
    if (selectedOption == LUA_SELECT_MENU_PREVIEW)
    {
        GUI_LCD_FillColor(COL(0), ROW(8) + 10, MENU_AREA_WIDTH, 28, GUI_WHITE);
        GUI_LCD_ShowString(COL(0), ROW(8) + 13, "预览文件", GUI_BLACK, GUI_WHITE);
    }
    else
    {
        GUI_LCD_ShowString(COL(0), ROW(8) + 13, "预览文件", GUI_WHITE, GUI_BLACK);
    }

    /* 运行选项 */
    if (selectedOption == LUA_SELECT_MENU_RUN)
    {
        GUI_LCD_FillColor(COL(0), ROW(9) + 10, MENU_AREA_WIDTH, 28, GUI_WHITE);
        GUI_LCD_ShowString(COL(0), ROW(9) + 13, "运行文件", GUI_BLACK, GUI_WHITE);
    }
    else
    {
        GUI_LCD_ShowString(COL(0), ROW(9) + 13, "运行文件", GUI_WHITE, GUI_BLACK);
    }

    GUI_LCD_ShowString(COL(0), ROW(11) + 3, "模式:返回列表", GUI_YELLOW, GUI_BLACK);
    
    /* 显示当前自启动状态（压缩显示） */
    if (g_ParamData.lua_autoBootEnabled)
    {
        FatFsFileInfo_T info = { 0 };
        FatFS_GetFileInfo(g_ParamData.lua_autoBootPath, &info);
        GUI_LCD_PrintfBlock(COL(0), ROW(12) + 3, MENU_AREA_WIDTH, 20, GUI_GREEN, GUI_BLACK, "自启动: %s", info.Name);
    }
    else
    {
        GUI_LCD_ShowString(COL(0), ROW(12) + 3, "自启动: 未启用", GUI_RED, GUI_BLACK);
    }
    
    /* 龙脉图像已删除（小屏无空间） */
}

/**
 * @brief 设置自启动
 */
void LuaRunner_SetAutoBoot(const char *fileName)
{
    if (fileName == NULL)
    {
        snprintf(s_ErrorMsg, sizeof(s_ErrorMsg), "未选择文件!");
        g_LuaRunState = LUA_MODE_ERROR;
        return;
    }

    strncpy(g_ParamData.lua_autoBootPath, fileName, sizeof(g_ParamData.lua_autoBootPath) - 1);
    g_ParamData.lua_autoBootPath[sizeof(g_ParamData.lua_autoBootPath) - 1] = '\0';
    g_ParamData.lua_autoBootEnabled = 1;
    
    Param_Save(0);
    
    FatFsFileInfo_T info = { 0 };
    FatFS_GetFileInfo(g_ParamData.lua_autoBootPath, &info);
    GUI_LCD_FillColor(COL(0), ROW(11), MENU_AREA_WIDTH, 30, GUI_BLACK);
    snprintf(s_ErrorMsg, sizeof(s_ErrorMsg), "自启动设置成功: %s", info.Name);
}

/**
 * @brief 取消自启动
 */
void LuaRunner_CancelAutoBoot(void)
{
    g_ParamData.lua_autoBootEnabled = 0;
    g_ParamData.lua_autoBootPath[0] = '\0';
    
    Param_Save(0);
    
    GUI_LCD_FillColor(COL(0), ROW(11), MENU_AREA_WIDTH, 30, GUI_BLACK);
    snprintf(s_ErrorMsg, sizeof(s_ErrorMsg), "自启动已取消");
}

/**
 * @brief 执行整个Lua文件
 */
void LuaRunner_ExecuteFile(const char *fileName)
{
    if (fileName == NULL || strlen(fileName) == 0)
    {
        GUI_LCD_ShowString(COL(0), ROW(2) + 3, "文件路径无效!", GUI_YELLOW, GUI_BLACK);
        g_LuaRunState = LUA_MODE_ERROR;
        return;
    }

    g_LuaRunState = LUA_MODE_RUNNING;

    bool submitResult = Lua_ExcuteFile(fileName);
    if (xSemaphoreTake(xLuaSemaphore, portMAX_DELAY) != pdTRUE)
    {
        vTaskDelete(NULL);
    }
    
    LuaRunner_FinishRun();

    Car_Stop();
}

/**
 * @brief 获取当前Lua执行状态
 */
uint8_t LuaRunner_GetState(void)
{
    return g_LuaRunState;
}

/**
 * @brief 获取最后的错误信息
 */
const char *LuaRunner_GetLastError(void)
{
    if (g_LuaRunState == LUA_MODE_ERROR)
    {
        return s_ErrorMsg;
    }
    return Lua_GetLastError();
}

/**
 * @brief 开始运行Lua脚本
 */
void LuaRunner_Start(const char *fileName)
{
    GUI_LCD_FillColor(COL(0), ROW(0), MENU_AREA_WIDTH, GUI_SCREEN_HEIGHT, GUI_BLACK);

    g_LuaRunState = LUA_MODE_RUNNING;

    GUI_LCD_FillColor(COL(0), ROW(0), MENU_AREA_WIDTH, TITLE_HEIGHT, GUI_BLUE);
    GUI_LCD_ShowString(COL(0), ROW(0) + 3, "Lua脚本运行中", GUI_WHITE, GUI_BLUE);

    GUI_LCD_ShowString(COL(0), ROW(1) + 3, "文件: ", GUI_WHITE, GUI_BLACK);
    GUI_LCD_ShowString(COL(5), ROW(1) + 3, fileName, GUI_YELLOW, GUI_BLACK);
    GUI_LCD_ShowString(COL(0), ROW(2) + 3, "状态:", GUI_WHITE, GUI_BLACK);
    GUI_LCD_ShowString(COL(5), ROW(2) + 3, "运行中  ", GUI_CYAN, GUI_BLACK);
}

/**
 * @brief 停止Lua脚本运行
 */
void LuaRunner_Stop(void)
{
    g_LuaRunState = LUA_MODE_IDLE;
}

/**
 * @brief 绘制Lua运行器主界面
 */
void LuaRunner_DrawMainInterface(const char *fileName)
{
    static uint32_t s_LastDrawTick = 0;

    if (Timer_GetDiffMs(s_LastDrawTick) < 200)
    {
        return;
    }
    s_LastDrawTick = HAL_GetTick();

    /* 显示标题和文件信息 */
    GUI_LCD_FillColor(COL(0), ROW(0), MENU_AREA_WIDTH, TITLE_HEIGHT, GUI_BLUE);
    
    GUI_LCD_ShowString(COL(0), ROW(1) + 3, "文件:", GUI_WHITE, GUI_BLACK);
    GUI_LCD_ShowString(COL(5), ROW(1) + 3, fileName, GUI_YELLOW, GUI_BLACK);

    GUI_LCD_ShowString(COL(0), ROW(2) + 3, "状态:", GUI_WHITE, GUI_BLACK);
    
    /* 龙脉图像已删除（小屏无空间） */
    
    switch (g_LuaRunState)
    {
    case LUA_MODE_ERROR:
        GUI_LCD_ShowString(COL(0), ROW(0) + 3, "Lua脚本运行错误", GUI_WHITE, GUI_BLUE);
        GUI_LCD_ShowString(COL(5), ROW(2) + 3, "错误  ", GUI_MAGENTA, GUI_BLACK);
        GUI_LCD_ShowString(COL(0), ROW(10) + 3, "任意键:退出      ", GUI_WHITE, GUI_BLACK);
        break;
    case LUA_MODE_IDLE:
        GUI_LCD_ShowString(COL(0), ROW(0) + 3, "Lua脚本运行完成", GUI_WHITE, GUI_BLUE);
        GUI_LCD_ShowString(COL(5), ROW(2) + 3, "完成  ", GUI_YELLOW, GUI_BLACK);
        GUI_LCD_ShowString(COL(0), ROW(10) + 3, "任意键:退出      ", GUI_WHITE, GUI_BLACK);
        break;
    default:
        GUI_LCD_ShowString(COL(0), ROW(0) + 3, "Lua脚本运行中  ", GUI_WHITE, GUI_BLUE);
        GUI_LCD_ShowString(COL(5), ROW(2) + 3, "运行中", GUI_CYAN, GUI_BLACK);
        GUI_LCD_ShowString(COL(0), ROW(10) + 3, "模式键:停止并退出", GUI_WHITE, GUI_BLACK);
        break;
    }
}

/**
 * @brief 文件选择回调函数
 */
void LuaRunner_FileSelectionCallback(FileSelector_T *selector, const char *fileName)
{
    LuaRunner_DrawSelectMenu(LUA_SELECT_MENU_RUN, fileName);
}

void LuaRunner_ShowFileList(FileSelector_T *selector)
{
    FileSelector_DrawFileList(&s_FileSelector);
    
    FatFsFileInfo_T info = { 0 };
    FatFS_GetFileInfo(g_ParamData.lua_autoBootPath, &info);
    
    /* 显示当前自启动状态 */
    if (g_ParamData.lua_autoBootEnabled)
    {
        FatFsFileInfo_T info = { 0 };
        FatFS_GetFileInfo(g_ParamData.lua_autoBootPath, &info);
        GUI_LCD_FillColor(COL(0), ROW(1) + 3, MENU_AREA_WIDTH, 24, GUI_BLACK);
        GUI_LCD_PrintfBlock(COL(0), ROW(1) + 5, MENU_AREA_WIDTH, 20, GUI_GREEN, GUI_BLACK, "自启动: %s", info.Name);
    }
    else
    {
        GUI_LCD_FillColor(COL(0), ROW(1) + 3, MENU_AREA_WIDTH, 24, GUI_BLACK);
        GUI_LCD_ShowString(COL(0), ROW(1) + 5, "未开启自启动", GUI_RED, GUI_BLACK);
    }
}

/**
 * @brief Lua运行器主函数
 */
uint16_t LuaRunner_Function(GUI_FuncItem_T *sender, GUI_MenuParam_T *param)
{
    static uint8_t s_SelectedOption = LUA_SELECT_MENU_RUN;
    uint8_t maxOptions = 4;

    /* 首次进入时初始化 */
    if (param->InitFlag != 0)
    {
        GUI_LCD_FillColor(COL(0), ROW(0), MENU_AREA_WIDTH, GUI_SCREEN_HEIGHT, GUI_BLACK);
        /* 龙脉图像已删除 */
        Key_ClearAll();
        LuaRunner_Init();
        LuaRunner_ShowFileList(&s_FileSelector);
        s_MenuUi = param->baseUI;
        return LUA_RUN_SELECT;
    }
    
    const char* fileName = FileSelector_GetCurrentFilePath(&s_FileSelector);

    switch (param->userState)
    {
    case LUA_RUN_SELECT:
    {
        if (Key_IsLongPressed(KEY_MODE))
        {
            LuaRunner_CancelAutoBoot();
            GUI_LCD_FillColor(COL(0), ROW(1) + 5, MENU_AREA_WIDTH, 24, GUI_BLACK);
            GUI_LCD_ShowString(COL(0), ROW(1) + 5, "自启动已取消!", GUI_YELLOW, GUI_BLACK);
            vTaskDelay(3000);
            LuaRunner_ShowFileList(&s_FileSelector);
            return LUA_RUN_SELECT;
        }
        else if (Key_IsAction(KEY_MODE))
        {
            Key_ClearAll();
            LuaRunner_Deinit();
            GUI_ExitPage(param->baseUI);
            return LUA_RUN_SELECT;
        }
        else if (Key_IsLongPressed(KEY_ENTER))
        {
            if (s_FileSelector.fileList.count <= 0) { return LUA_RUN_SELECT; }
            
            LuaRunner_Start(fileName);
            LuaRunner_ExecuteFile(fileName);
            return LUA_RUN_RUNNING;
        }
        else if (Key_IsAction(KEY_ENTER))
        {
            if (s_FileSelector.fileList.count <= 0) { return LUA_RUN_SELECT; }
            
            LuaRunner_DrawSelectMenu(s_SelectedOption, fileName);
            return LUA_RUN_SELECT_MENU;
        }
        else
        {
            FileSelector_HandleKeyInput(&s_FileSelector, LuaRunner_FileSelectionCallback);
        }
        return LUA_RUN_SELECT;
    }
    case LUA_RUN_SELECT_MENU:
    {
        if (Key_IsAction(KEY_UP))
        {
            s_SelectedOption = (s_SelectedOption + 1) % maxOptions;
            LuaRunner_DrawSelectMenu(s_SelectedOption, fileName);
        }
        else if (Key_IsAction(KEY_DOWN))
        {
            s_SelectedOption = (s_SelectedOption + maxOptions - 1) % maxOptions;
            LuaRunner_DrawSelectMenu(s_SelectedOption, fileName);
        }
        else if (Key_IsAction(KEY_ENTER))
        {
            if (s_FileSelector.fileList.count <= 0) { return LUA_RUN_SELECT; }
            
            switch (s_SelectedOption)
            {
            case LUA_SELECT_MENU_RUN:
                LuaRunner_Start(fileName);
                LuaRunner_ExecuteFile(fileName);
                return LUA_RUN_RUNNING;
            case LUA_SELECT_MENU_PREVIEW:
                LuaRunner_PreviewFile(fileName);
                return LUA_RUN_PREVIEW;
            case LUA_SELECT_MENU_SET_AUTO:
                LuaRunner_SetAutoBoot(fileName);
                GUI_LCD_ShowString(COL(0), ROW(8) + 3, s_ErrorMsg, GUI_GREEN, GUI_BLACK);
                vTaskDelay(3000);
                break;
            case LUA_SELECT_MENU_CANCEL_AUTO:
                LuaRunner_CancelAutoBoot();
                GUI_LCD_ShowString(COL(0), ROW(8) + 3, s_ErrorMsg, GUI_GREEN, GUI_BLACK);
                vTaskDelay(3000);
                break;
            }
            LuaRunner_ShowFileList(&s_FileSelector);
            return LUA_RUN_SELECT;
        }
        else if (Key_IsAction(KEY_MODE))
        {
            LuaRunner_ShowFileList(&s_FileSelector);
            return LUA_RUN_SELECT;
        }
        return LUA_RUN_SELECT_MENU;
    }
    case LUA_RUN_PREVIEW:
    {
        if (Key_IsAction(KEY_MODE))
        {
            LuaRunner_ShowFileList(&s_FileSelector);
            return LUA_RUN_SELECT;
        }
        return LUA_RUN_PREVIEW;
    }
    case LUA_RUN_RUNNING:
    {
        if (g_LuaRunState == LUA_MODE_RUNNING)
        {
            GUI_LCD_FillColor(COL(0), ROW(0), MENU_AREA_WIDTH, GUI_SCREEN_HEIGHT, GUI_BLACK);
            LuaRunner_DrawMainInterface(fileName);
            LuaRunner_ExecuteFile(fileName);
            return LUA_RUN_RUNNING;
        }
        else
        {
            LuaRunner_DrawMainInterface(fileName);
            return LUA_RUN_FINISH;
        }
    }
    case LUA_RUN_FINISH:
    {
        if (Key_IsAnyKeyPressed() != 0)
        {
            LuaRunner_Stop();
            LuaRunner_Deinit();
            g_LuaRunState = LUA_MODE_IDLE;
            GUI_ExitPage(param->baseUI);
            return LUA_RUN_SELECT;
        }
        return LUA_RUN_FINISH;
    }
    default:
        return LUA_RUN_SELECT;
    }
}
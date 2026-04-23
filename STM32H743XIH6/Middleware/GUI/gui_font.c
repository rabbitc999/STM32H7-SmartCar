#include "gui.h"
#include <string.h>

/* 外部字体信息结构体定义 */
GUI_FontInfo_T g_GUI_FontASCII_12;
GUI_FontInfo_T g_GUI_FontASCII_16;
GUI_FontInfo_T g_GUI_FontASCII_24;
GUI_FontInfo_T g_GUI_FontASCII_32;
GUI_FontInfo_T g_GUI_FontGB2312_12;
GUI_FontInfo_T g_GUI_FontGB2312_16;
GUI_FontInfo_T g_GUI_FontGB2312_24;
GUI_FontInfo_T g_GUI_FontGB2312_32;

/**
 * @brief 根据字体类型获取GB2312字体信息
 * @param FontType 字体类型
 * @return GB2312字体信息指针
 */
static GUI_GB2312Font_T *GUI_GetGb2312Font(GUI_FontType_T FontType)
{
    switch (FontType)
    {
    case GUI_FONT_TYPE_GB2312_12: return &g_GUI_Font12;
    case GUI_FONT_TYPE_GB2312_16: return &g_GUI_Font16;
    case GUI_FONT_TYPE_GB2312_24: return &g_GUI_Font24;
    case GUI_FONT_TYPE_GB2312_32: return &g_GUI_Font32;
    default: return NULL;
    }
}

/**
 * @brief 根据字体类型获取ASCII字体信息
 * @param FontType 字体类型
 * @param Width 输出参数，返回字符宽度
 * @param Height 输出参数，返回字符高度
 * @return ASCII字体数据指针
 */
static const void *GUI_GetAsciiFont(GUI_FontType_T FontType, uint16_t *Width, uint16_t *Height, uint16_t *fontsize)
{
    switch (FontType)
    {
    case GUI_FONT_TYPE_ASCII_12:
        *Width = 8;
        *Height = 16;
        *fontsize = 12;
        return g_AsciiFont12x6;
    
    case GUI_FONT_TYPE_ASCII_16:
        *Width = 8;
        *Height = 16;
        *fontsize = 16;
        return g_AsciiFont16x8;

    case GUI_FONT_TYPE_ASCII_24:
        *Width = 8;
        *Height = 16;
        *fontsize = 48;
        return g_AsciiFont24x12;
    
    case GUI_FONT_TYPE_ASCII_32:
        *Width = 8;
        *Height = 16;
        *fontsize = 64;
        return g_AsciiFont32x16;
    
    default:
        *Width = 0;
        *Height = 0;
        *fontsize = 0;
        return NULL;
    }
}

/**
 * @brief 加载GB2312字体文件到内存
 * @param pFont GB2312字体信息指针
 * @return 加载结果：0=成功，非0=失败
 */
static int8_t GUI_LoadGb2312Font(GUI_GB2312Font_T *pFont)
{
    if (pFont->InitFlag == 1)
    {
        return 0;
    }
    
    /* 打开字体文件 */
    if (FatFS_ReadFileAll(MP_RAM_EX, pFont->filePath, &pFont->buffer) == 0 || pFont->buffer == NULL)
    {
        return 1;
    }
    
    pFont->InitFlag = 1;

    return 0;
}

/**
 * @brief 获取GB2312字符点阵数据
 * @param pFont GB2312字体信息指针
 * @param code GB2312编码
 * @param buffer 输出缓冲区
 * @return 获取结果：0=成功，非0=失败
 */
static int8_t GUI_GetGb2312CharData(GUI_GB2312Font_T *pFont, uint16_t code, uint8_t *buffer)
{
    if (code > 0xFEFE)
    {
        return -1;
    }

    /* 加载字体文件 */
    int8_t result = GUI_LoadGb2312Font(pFont);
    if (result != 0)
    {
        return result;
    }

    /* 计算偏移地址 */
    uint8_t gb2312_h = code >> 8;
    uint8_t gb2312_l = code & 0x00FF;
    uint32_t offset = ((gb2312_h - 0xa1) * 94 + gb2312_l - 0xa1) * pFont->singleSize;

    /* 复制数据 */
    Memory_Copy(buffer, pFont->buffer + offset, pFont->singleSize);

    return 0;
}

/**
 * @brief 初始化字体信息结构体
 * @param pFont 字体信息结构体指针
 * @param FontType 字体类型
 * @return 初始化结果：0=成功，非0=失败
 */
int8_t GUI_FontInit(GUI_FontInfo_T *pFont, GUI_FontType_T FontType)
{
    if (pFont == NULL)
    {
        return -1;
    }

    /* 清零结构体 */
    Memory_Set(pFont, 0, sizeof(GUI_FontInfo_T));

    /* 设置回调函数 */
    pFont->FontBufferInit = GUI_FontBufferInit;
    pFont->getFontBuffer = GUI_FontGetBuffer;

    /* 根据字体类型设置参数 */
    switch (FontType)
    {
    case GUI_FONT_TYPE_ASCII_12:
        pFont->FontHeight = 12;
        pFont->asciiFontWidth = 6;
        pFont->otherFontWidth = 6;
        pFont->encoding = GUI_FONT_ENCODING_ASCII;
        break;
    
    case GUI_FONT_TYPE_ASCII_16:
        pFont->FontHeight = 16;
        pFont->asciiFontWidth = 8;
        pFont->otherFontWidth = 8;
        pFont->encoding = GUI_FONT_ENCODING_ASCII;
        break;

    case GUI_FONT_TYPE_ASCII_24:
        pFont->FontHeight = 24;
        pFont->asciiFontWidth = 12;
        pFont->otherFontWidth = 12;
        pFont->encoding = GUI_FONT_ENCODING_ASCII;
        break;
    
    case GUI_FONT_TYPE_ASCII_32:
        pFont->FontHeight = 32;
        pFont->asciiFontWidth = 16;
        pFont->otherFontWidth = 16;
        pFont->encoding = GUI_FONT_ENCODING_ASCII;
        break;
    
    case GUI_FONT_TYPE_GB2312_12:
        pFont->FontHeight = 12;
        pFont->asciiFontWidth = 6;
        pFont->otherFontWidth = 12;
        pFont->encoding = GUI_FONT_ENCODING_GB2312;
        break;
    
    case GUI_FONT_TYPE_GB2312_16:
        pFont->FontHeight = 16;
        pFont->asciiFontWidth = 8;
        pFont->otherFontWidth = 16;
        pFont->encoding = GUI_FONT_ENCODING_GB2312;
        break;
    
    case GUI_FONT_TYPE_GB2312_24:
        pFont->FontHeight = 24;
        pFont->asciiFontWidth = 12;
        pFont->otherFontWidth = 24;
        pFont->encoding = GUI_FONT_ENCODING_GB2312;
        break;
    
    case GUI_FONT_TYPE_GB2312_32:
        pFont->FontHeight = 32;
        pFont->asciiFontWidth = 16;
        pFont->otherFontWidth = 32;
        pFont->encoding = GUI_FONT_ENCODING_GB2312;
        break;

    default:
        return -2;
    }

    /* 保存字体类型到tagInfo */
    pFont->tagInfo = (void *)(uintptr_t)FontType;

    return 0;
}

/**
 * @brief 字体缓冲区初始化回调函数
 * @param pFont 字体信息结构体指针
 */
void GUI_FontBufferInit(GUI_FontInfo_T *pFont)
{
    if (pFont == NULL || pFont->tagInfo == NULL)
    {
        return;
    }

    pFont->InitFlag = 1;
}

/**
 * @brief 获取字体点阵数据回调函数
 * @param pFont 字体信息结构体指针
 * @param ch 字符数据（支持多字节字符）
 * @param FontBuffer 输出参数，返回字符点阵数据缓冲区指针
 * @param FontWidth 字符宽度
 * @param FontHeight 字符高度
 */
void GUI_FontGetBuffer(GUI_FontInfo_T *pFont, char ch[4], uint8_t **FontBuffer, uint16_t FontWidth, uint16_t FontHeight)
{
    if (pFont == NULL || FontBuffer == NULL || ch == NULL)
    {
        return;
    }

    GUI_FontType_T FontType = (GUI_FontType_T)(uintptr_t)pFont->tagInfo;

    /* ASCII字体处理 */
    if (FontType == GUI_FONT_TYPE_ASCII_12 || FontType == GUI_FONT_TYPE_ASCII_16 || FontType == GUI_FONT_TYPE_ASCII_24 || FontType == GUI_FONT_TYPE_ASCII_32)
    {
        uint16_t Width, Height, fontsize;
        const void *asciiFont = GUI_GetAsciiFont(FontType, &Width, &Height, &fontsize);

        if (asciiFont && (uint8_t)ch[0] >= ' ' && (uint8_t)ch[0] <= '~')
        {
            uint8_t charIndex = (uint8_t)ch[0] - ' ';
            *FontBuffer = (uint8_t *)asciiFont + charIndex * Height;
            return;
        }
    }

    /* GB2312字体处理 */
    if (FontType == GUI_FONT_TYPE_GB2312_12 || FontType == GUI_FONT_TYPE_GB2312_16 || FontType == GUI_FONT_TYPE_GB2312_24 || FontType == GUI_FONT_TYPE_GB2312_32)
    {
        GUI_GB2312Font_T *gbFont = GUI_GetGb2312Font(FontType);
        if (gbFont == NULL)
        {
            return;
        }

        /* 判断是否为ASCII字符 */
        if ((uint8_t)ch[0] < 0x80)
        {
            /* ASCII字符，使用对应的ASCII字体 */
            GUI_FontType_T asciiType;
            switch (FontType)
            {
            case GUI_FONT_TYPE_GB2312_12: asciiType = GUI_FONT_TYPE_ASCII_12; break;
            case GUI_FONT_TYPE_GB2312_16: asciiType = GUI_FONT_TYPE_ASCII_16; break;
            case GUI_FONT_TYPE_GB2312_24: asciiType = GUI_FONT_TYPE_ASCII_24; break;
            case GUI_FONT_TYPE_GB2312_32: asciiType = GUI_FONT_TYPE_ASCII_32; break;
            default: return;
            }

            uint16_t Width, Height, fontsize;
            const void *asciiFont = GUI_GetAsciiFont(asciiType, &Width, &Height, &fontsize);
            if (asciiFont && (uint8_t)ch[0] >= ' ' && (uint8_t)ch[0] <= '~')
            {
                uint8_t charIndex = (uint8_t)ch[0] - ' ';
                *FontBuffer = (uint8_t *)asciiFont + charIndex * fontsize;
                return;
            }
        }
        else
        {
            /* GB2312中文字符 */
            uint16_t code = ((uint8_t)ch[0] << 8) | (uint8_t)ch[1];

            /* 使用静态缓冲区存储字模数据 */
            static uint8_t charBuffer[128];  /* 最大支持32x32字体（128字节） */

            if (GUI_GetGb2312CharData(gbFont, code, charBuffer) == 0)
            {
                *FontBuffer = charBuffer;
                return;
            }
            else
            {
                Memory_Set(charBuffer, 0, 128);
                *FontBuffer = charBuffer;
                return;
            }
        }
    }

    /* 如果都失败，返回空 */
    *FontBuffer = NULL;
}

/**
 * @brief 释放字体资源
 * @param pFont 字体信息结构体指针
 */
void GUI_FontDeinit(GUI_FontInfo_T *pFont)
{
    if (pFont == NULL)
    {
        return;
    }

    pFont->InitFlag = 0;
}

/* ==================== 公共接口函数实现 ==================== */

/**
 * @brief 初始化所有字体（一次性完成）
 * @return 初始化结果：0=成功，非0=失败
 */
int8_t GUI_FontInitAll(void)
{
    int8_t result = 0;

    /* 初始化ASCII字体 */
    result |= GUI_FontInit(&g_GUI_FontASCII_12, GUI_FONT_TYPE_ASCII_12);
    result |= GUI_FontInit(&g_GUI_FontASCII_16, GUI_FONT_TYPE_ASCII_16);
    result |= GUI_FontInit(&g_GUI_FontASCII_24, GUI_FONT_TYPE_ASCII_24);
    result |= GUI_FontInit(&g_GUI_FontASCII_32, GUI_FONT_TYPE_ASCII_32);

    /* 初始化GB2312字体 */
    result |= GUI_FontInit(&g_GUI_FontGB2312_12, GUI_FONT_TYPE_GB2312_12);
    result |= GUI_FontInit(&g_GUI_FontGB2312_16, GUI_FONT_TYPE_GB2312_16);
    result |= GUI_FontInit(&g_GUI_FontGB2312_24, GUI_FONT_TYPE_GB2312_24);
    result |= GUI_FontInit(&g_GUI_FontGB2312_32, GUI_FONT_TYPE_GB2312_32);

    return result;
}

/**
 * @brief 根据字体类型获取字体信息结构体
 * @param FontType 字体类型
 * @return 字体信息结构体指针
 */
GUI_FontInfo_T *GUI_FontGetInfo(GUI_FontType_T FontType)
{
    switch (FontType)
    {
    case GUI_FONT_TYPE_ASCII_12: return &g_GUI_FontASCII_12;
    case GUI_FONT_TYPE_ASCII_16: return &g_GUI_FontASCII_16;
    case GUI_FONT_TYPE_ASCII_24: return &g_GUI_FontASCII_24;
    case GUI_FONT_TYPE_ASCII_32: return &g_GUI_FontASCII_32;
    case GUI_FONT_TYPE_GB2312_12: return &g_GUI_FontGB2312_12;
    case GUI_FONT_TYPE_GB2312_16: return &g_GUI_FontGB2312_16;
    case GUI_FONT_TYPE_GB2312_24: return &g_GUI_FontGB2312_24;
    case GUI_FONT_TYPE_GB2312_32: return &g_GUI_FontGB2312_32;
    default: return NULL;
    }
}

/**
 * @brief 释放所有字体资源
 */
void GUI_FontDeinitAll(void)
{
    GUI_FontInfo_T *fonts[] = {
        &g_GUI_FontASCII_12, &g_GUI_FontASCII_16, &g_GUI_FontASCII_24, &g_GUI_FontASCII_32,
        &g_GUI_FontGB2312_12, &g_GUI_FontGB2312_16, &g_GUI_FontGB2312_24, &g_GUI_FontGB2312_32
    };

    for (uint32_t i = 0; i < sizeof(fonts) / sizeof(fonts[0]); i++)
    {
        fonts[i]->InitFlag = 0;
    }
}

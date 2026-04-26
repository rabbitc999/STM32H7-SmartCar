/*
 *---------------------------------------------------------------
 *                        Lvgl Font Tool
 *
 * 注:使用unicode编码
 * 注:本字体文件由Lvgl Font Tool V0.4 生成
 * 作者:阿里(qq:617622104)
 *---------------------------------------------------------------
 */

#include "lvgl.h"
#include "file.h"

typedef struct
{
    uint16_t min;
    uint16_t max;
    uint8_t bpp;
    uint8_t reserved[3];
} x_header_t;

typedef struct
{
    uint32_t pos;
} x_table_t;

typedef struct
{
    uint8_t adv_w;
    uint8_t box_w;
    uint8_t box_h;
    int8_t ofs_x;
    int8_t ofs_y;
    uint8_t r;
} glyph_dsc_t;

static const x_header_t __g_xbf_hd = {
    .min = 0x0009,
    .max = 0xffe5,
    .bpp = 8,
};

#define FONT_MASK_NUMBER 0x16161616
static uint8_t font_buffer[462], init_flag = 0;

static uint8_t *__user_font_getdata(int offset, int size)
{
    if (init_flag) { goto load_buffer; }
    
    uint32_t mask = 0;
    if (W25QXX_ReadBuffer((uint8_t *)&mask, QSPI_ADDR_FONT_16, 4) != W25QXX_OK || mask != FONT_MASK_NUMBER)
    {
        // 从外部文件读取
        uint32_t file_size = FatFS_GetFileSize("0:/font/CH_Font_16.bin");
        if (file_size == 0) goto error;

        uint32_t *buffer = (uint32_t *)Memory_Malloc(MP_RAM_EX, file_size + 4);
        if (buffer == NULL) goto error;

        while (FatFS_ReadFile("0:/font/CH_Font_16.bin", (uint8_t *)buffer + 4, file_size + 4) != file_size);

        buffer[0] = FONT_MASK_NUMBER;

        LCD_ShowString(0, 3, "Load 16x16 Font!!!", LCD_WHITE, LCD_BLACK);
        if (W25QXX_WriteBuffer((uint8_t *)buffer, QSPI_ADDR_FONT_16, file_size) != W25QXX_OK)
        {
            RTC_WriteBKP(0x22161235);
            HAL_Delay(500);
            NVIC_SystemReset();
        }
        
        Memory_Free(MP_RAM_EX, buffer);
    }
    init_flag = 1;
    
load_buffer:
    // 读取数据到 font_buffer
    if (W25QXX_ReadBuffer(font_buffer, QSPI_ADDR_FONT_16 + offset + 4, size) != W25QXX_OK)
    {
        goto error;
    }
    return font_buffer;

error:
    RTC_WriteBKP(0x22121234);
    HAL_Delay(500);
    NVIC_SystemReset();
    return NULL;


    // 如字模保存在SPI FLASH, SPIFLASH_Read(__g_font_buf,offset,size);
    // 如字模已加载到SDRAM,直接返回偏移地址即可如:return (uint8_t*)(sdram_fontddr+offset);
    if (FatFS_ReadFileAtOffset("0:/font/CH_Font_16.bin", font_buffer, size, offset) == 0)
    {
        RTC_WriteBKP(0x22161234);
        HAL_Delay(500);
        NVIC_SystemReset();
    }

    return font_buffer;
}

static const uint8_t *__user_font_get_bitmap(const lv_font_t *font, uint32_t unicode_letter)
{
    if (unicode_letter > __g_xbf_hd.max || unicode_letter < __g_xbf_hd.min)
    {
        return NULL;
    }
    uint32_t unicode_offset = sizeof(x_header_t) + (unicode_letter - __g_xbf_hd.min) * 4;
    uint32_t *p_pos = (uint32_t *)__user_font_getdata(unicode_offset, 4);
    if (p_pos[0] != 0)
    {
        uint32_t pos = p_pos[0];
        glyph_dsc_t *gdsc = (glyph_dsc_t *)__user_font_getdata(pos, sizeof(glyph_dsc_t));
        return __user_font_getdata(pos + sizeof(glyph_dsc_t), gdsc->box_w * gdsc->box_h * __g_xbf_hd.bpp / 8);
    }
    return NULL;
}

static bool __user_font_get_glyph_dsc(const lv_font_t *font, lv_font_glyph_dsc_t *dsc_out, uint32_t unicode_letter, uint32_t unicode_letter_next)
{
    if (unicode_letter > __g_xbf_hd.max || unicode_letter < __g_xbf_hd.min)
    {
        return NULL;
    }
    uint32_t unicode_offset = sizeof(x_header_t) + (unicode_letter - __g_xbf_hd.min) * 4;
    uint32_t *p_pos = (uint32_t *)__user_font_getdata(unicode_offset, 4);
    if (p_pos[0] != 0)
    {
        glyph_dsc_t *gdsc = (glyph_dsc_t *)__user_font_getdata(p_pos[0], sizeof(glyph_dsc_t));
        dsc_out->adv_w = gdsc->adv_w;
        dsc_out->box_h = gdsc->box_h;
        dsc_out->box_w = gdsc->box_w;
        dsc_out->ofs_x = gdsc->ofs_x;
        dsc_out->ofs_y = gdsc->ofs_y;
        dsc_out->bpp = __g_xbf_hd.bpp;
        return true;
    }
    return false;
}

// YaHei Consolas Hybrid
// 字模高度：21
// XBF字体,外部bin文件
lv_font_t CH_Font_16 = {
    .get_glyph_bitmap = __user_font_get_bitmap,
    .get_glyph_dsc = __user_font_get_glyph_dsc,
    .line_height = 21,
    .base_line = 0,
};

#ifndef HARDWARE_LCD_FONT_H
#define HARDWARE_LCD_FONT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

extern const uint8_t LCD_F12X06[][12];
extern const uint8_t LCD_F16X08[][16];
extern const uint8_t LCD_F24X12[][48];
extern const uint8_t LCD_F32X16[][64];

typedef struct __ChineseCell_t
{
    uint8_t Data[32];         /* 字模数据 */
    const const char Index[3]; /* 字符数据 */
} ChineseCell_t;

/*汉字字模数据声明*/
extern const ChineseCell_t LCD_CF16x16[];

#ifdef __cplusplus
}
#endif

#endif

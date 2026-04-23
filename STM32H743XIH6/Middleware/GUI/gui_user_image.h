#ifndef __GUI_USER_IMAGE_H
#define __GUI_USER_IMAGE_H

#ifdef __cplusplus
extern "C" {
#endif

extern const unsigned char gImage_BatPencent0[800];
extern const unsigned char gImage_BatPencent15[800];
extern const unsigned char gImage_BatPencent30[800];
extern const unsigned char gImage_BatPencent50[800];
extern const unsigned char gImage_BatPencent75[800];
extern const unsigned char gImage_BatPower[800];
extern const unsigned char gImage_image[422400];

const unsigned char* GUI_GetBatteryIcon(unsigned char pencent);

#ifdef __cplusplus
}
#endif

#endif

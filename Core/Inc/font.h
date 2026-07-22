#ifndef __FONT_H
#define __FONT_H
#include "stdint.h"
#include "string.h"
typedef struct ASCIIFont {
  uint8_t h;
  uint8_t w;
  uint8_t *chars;
} ASCIIFont;

extern const ASCIIFont afont8x6;
extern const ASCIIFont afont12x6;
extern const ASCIIFont afont16x8;
extern const ASCIIFont afont24x12;

/**
 * @brief 字体结构体
 * @note  字库前4字节存储utf8编码 剩余字节存储字模数据
 * @note 字库数据可以使用波特律动LED取模助手生成(https://led.baud-dance.com)
 */
typedef struct Font {
  uint8_t h;              // 字高度
  uint8_t w;              // 字宽度
  const uint8_t *chars;   // 字库 字库前4字节存储utf8编码 剩余字节存储字模数据
  uint8_t len;            // 字库长度 超过256则请改为uint16_t
  const ASCIIFont *ascii; // 缺省ASCII字体 当字库中没有对应字符且需要显示ASCII字符时使用
} Font;

/**
 * @brief 图片结构体
 * @note  图片数据可以使用波特律动LED取模助手生成(https://led.baud-dance.com)
 */
typedef struct Image {
  uint8_t w;           // 图片宽度
  uint8_t h;           // 图片高度
  const uint8_t *data; // 图片数据
} Image;

extern const Image  cat1Img, cat2Img, cat3Img, cat4Img, cat5Img, cat6Img, cat7Img, 
                    cat8Img, cat9Img, cat10Img, cat11Img, cat12Img, cat13Img, cat14Img, 
                    cat15Img, cat16Img, cat17Img, cat18Img, cat19Img, cat20Img, cat21Img, 
                    cat22Img, cat23Img, cat24Img, cat25Img, cat26Img, cat27Img;

extern const Image cat2_1Img, cat2_2Img, cat2_3Img, cat2_4Img, cat2_5Img, cat2_6Img, cat2_7Img,
                    cat2_8Img, cat2_9Img, cat2_10Img, cat2_11Img;

extern const Image cat3_1Img, cat3_2Img, cat3_3Img, cat3_4Img, cat3_5Img, cat3_6Img, cat3_7Img,
                    cat3_8Img, cat3_9Img, cat3_10Img, cat3_11Img;

#endif // __FONT_H

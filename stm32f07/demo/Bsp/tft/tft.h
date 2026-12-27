#ifndef __TFT_H__
#define __TFT_H__

#include "main.h"

/* ========== 屏幕参数 ========== */
#define TFT_WIDTH  240
#define TFT_HEIGHT 320

/* ========== 常用颜色 (RGB565) ========== */
#define TFT_BLACK       0x0000
#define TFT_WHITE       0xFFFF
#define TFT_RED         0xF800
#define TFT_GREEN       0x07E0
#define TFT_BLUE        0x001F
#define TFT_CYAN        0x07FF
#define TFT_MAGENTA     0xF81F
#define TFT_YELLOW      0xFFE0
#define TFT_GRAY        0x8430
#define TFT_DARKGRAY    0x4208

/* ========== API ========== */
void TFT_Init(void);
void TFT_SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
void TFT_FillScreen(uint16_t color);
void TFT_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void TFT_DrawPixel(uint16_t x, uint16_t y, uint16_t color);
void TFT_DrawChar(uint16_t x, uint16_t y, char ch, uint16_t fg, uint16_t bg);
void TFT_DrawString(uint16_t x, uint16_t y, const char *str, uint16_t fg, uint16_t bg);
void TFT_SetRotation(uint8_t rot);

#endif /* __TFT_H__ */

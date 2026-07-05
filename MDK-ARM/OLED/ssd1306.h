#ifndef __SSD1306_H
#define __SSD1306_H

#include "main.h"
#include <stdint.h>

#define SSD1306_WIDTH        128
#define SSD1306_HEIGHT       64

/* 7位I2C地址为0x3C。STM32 HAL使用左移1位后的地址。 */
#define SSD1306_I2C_ADDR     (0x3C << 1)

typedef enum
{
    Black = 0x00,
    White = 0x01
} SSD1306_COLOR;

typedef struct
{
    uint16_t Width;
    uint16_t Height;
    const uint16_t *data;
} FontDef;

void SSD1306_Init(void);
void SSD1306_UpdateScreen(void);
void SSD1306_Fill(SSD1306_COLOR color);
void SSD1306_DrawPixel(uint8_t x, uint8_t y, SSD1306_COLOR color);
void SSD1306_SetCursor(uint8_t x, uint8_t y);
char SSD1306_WriteChar(char ch, FontDef Font, SSD1306_COLOR color);
char SSD1306_WriteString(const char *str, FontDef Font, SSD1306_COLOR color);

#endif

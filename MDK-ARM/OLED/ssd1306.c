#include "ssd1306.h"

#include <string.h>

/* CubeMX生成的I2C1句柄 */
extern I2C_HandleTypeDef hi2c1;

static uint8_t SSD1306_Buffer[SSD1306_WIDTH * SSD1306_HEIGHT / 8];
static uint8_t CurrentX = 0;
static uint8_t CurrentY = 0;

/**
 * @brief Send one command byte to the SSD1306 controller over I2C.
 * @param command SSD1306 command value.
 */
static void SSD1306_WriteCommand(uint8_t command)
{
    uint8_t data[2];
    data[0] = 0x00;
    data[1] = command;

    HAL_I2C_Master_Transmit(&hi2c1,
                            SSD1306_I2C_ADDR,
                            data,
                            2,
                            HAL_MAX_DELAY);
}

/**
 * @brief Return the 5-column bitmap glyph used by the lightweight font path.
 * @param ch Character to draw.
 * @return Pointer to a 5-byte glyph; unsupported characters map to space.
 */
static const uint8_t* SSD1306_GetGlyph(char ch)
{
    static const uint8_t GLYPH_SPACE[5] = {0x00,0x00,0x00,0x00,0x00};
    static const uint8_t GLYPH_DASH [5] = {0x08,0x08,0x08,0x08,0x08};
    static const uint8_t GLYPH_COLON[5] = {0x00,0x14,0x00,0x14,0x00};

    static const uint8_t GLYPH_0[5] = {0x3E,0x51,0x49,0x45,0x3E};
    static const uint8_t GLYPH_1[5] = {0x00,0x42,0x7F,0x40,0x00};
    static const uint8_t GLYPH_2[5] = {0x42,0x61,0x51,0x49,0x46};
    static const uint8_t GLYPH_3[5] = {0x21,0x41,0x45,0x4B,0x31};
    static const uint8_t GLYPH_4[5] = {0x18,0x14,0x12,0x7F,0x10};
    static const uint8_t GLYPH_5[5] = {0x27,0x45,0x45,0x45,0x39};
    static const uint8_t GLYPH_6[5] = {0x3C,0x4A,0x49,0x49,0x30};
    static const uint8_t GLYPH_7[5] = {0x01,0x71,0x09,0x05,0x03};
    static const uint8_t GLYPH_8[5] = {0x36,0x49,0x49,0x49,0x36};
    static const uint8_t GLYPH_9[5] = {0x06,0x49,0x49,0x29,0x1E};

    static const uint8_t GLYPH_H[5] = {0x7F,0x08,0x08,0x08,0x7F};
    static const uint8_t GLYPH_E[5] = {0x7F,0x49,0x49,0x49,0x41};
    static const uint8_t GLYPH_L[5] = {0x7F,0x40,0x40,0x40,0x40};
    static const uint8_t GLYPH_O[5] = {0x3E,0x41,0x41,0x41,0x3E};

    switch (ch)
    {
        case '0': return GLYPH_0;
        case '1': return GLYPH_1;
        case '2': return GLYPH_2;
        case '3': return GLYPH_3;
        case '4': return GLYPH_4;
        case '5': return GLYPH_5;
        case '6': return GLYPH_6;
        case '7': return GLYPH_7;
        case '8': return GLYPH_8;
        case '9': return GLYPH_9;
        case ':': return GLYPH_COLON;
        case '-': return GLYPH_DASH;
        case 'H': return GLYPH_H;
        case 'E': return GLYPH_E;
        case 'L': return GLYPH_L;
        case 'O': return GLYPH_O;
        case ' ': return GLYPH_SPACE;
        default:  return GLYPH_SPACE;
    }
}

/**
 * @brief Initialize the SSD1306 panel and clear the screen buffer.
 */
void SSD1306_Init(void)
{
    HAL_Delay(100);

    SSD1306_WriteCommand(0xAE); // Display OFF
    SSD1306_WriteCommand(0x20); // Memory addressing mode
    SSD1306_WriteCommand(0x00); // Horizontal addressing mode
    SSD1306_WriteCommand(0xB0);
    SSD1306_WriteCommand(0xC8);
    SSD1306_WriteCommand(0x00);
    SSD1306_WriteCommand(0x10);
    SSD1306_WriteCommand(0x40);
    SSD1306_WriteCommand(0x81);
    SSD1306_WriteCommand(0x7F);
    SSD1306_WriteCommand(0xA1);
    SSD1306_WriteCommand(0xA6);
    SSD1306_WriteCommand(0xA8);
    SSD1306_WriteCommand(0x3F);
    SSD1306_WriteCommand(0xA4);
    SSD1306_WriteCommand(0xD3);
    SSD1306_WriteCommand(0x00);
    SSD1306_WriteCommand(0xD5);
    SSD1306_WriteCommand(0x80);
    SSD1306_WriteCommand(0xD9);
    SSD1306_WriteCommand(0xF1);
    SSD1306_WriteCommand(0xDA);
    SSD1306_WriteCommand(0x12);
    SSD1306_WriteCommand(0xDB);
    SSD1306_WriteCommand(0x40);
    SSD1306_WriteCommand(0x8D);
    SSD1306_WriteCommand(0x14);
    SSD1306_WriteCommand(0xAF); // Display ON

    SSD1306_Fill(Black);
    SSD1306_UpdateScreen();
}

/**
 * @brief Transfer the whole framebuffer to the OLED panel.
 *
 * The SSD1306 display RAM is updated page by page. Each page contains
 * 8 vertical pixels for every column on the screen.
 */
void SSD1306_UpdateScreen(void)
{
    uint8_t page;

    for (page = 0; page < 8; page++)
    {
        SSD1306_WriteCommand(0xB0 + page);
        SSD1306_WriteCommand(0x00);
        SSD1306_WriteCommand(0x10);

        uint8_t data[SSD1306_WIDTH + 1];
        data[0] = 0x40;
        memcpy(&data[1], &SSD1306_Buffer[SSD1306_WIDTH * page], SSD1306_WIDTH);

        HAL_I2C_Master_Transmit(&hi2c1,
                                SSD1306_I2C_ADDR,
                                data,
                                sizeof(data),
                                HAL_MAX_DELAY);
    }
}

/**
 * @brief Fill the local framebuffer with one color.
 * @param color Black clears all bits, White sets all bits.
 */
void SSD1306_Fill(SSD1306_COLOR color)
{
    memset(SSD1306_Buffer,
           color == Black ? 0x00 : 0xFF,
           sizeof(SSD1306_Buffer));
}

/**
 * @brief Set or clear a single pixel in the local framebuffer.
 * @param x Horizontal pixel coordinate.
 * @param y Vertical pixel coordinate.
 * @param color Pixel color to write.
 */
void SSD1306_DrawPixel(uint8_t x, uint8_t y, SSD1306_COLOR color)
{
    if (x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT)
        return;

    if (color == White)
        SSD1306_Buffer[x + (y / 8) * SSD1306_WIDTH] |= (1 << (y % 8));
    else
        SSD1306_Buffer[x + (y / 8) * SSD1306_WIDTH] &= ~(1 << (y % 8));
}

/**
 * @brief Set the text drawing cursor position.
 * @param x Horizontal pixel coordinate for the next character.
 * @param y Vertical pixel coordinate for the next character.
 */
void SSD1306_SetCursor(uint8_t x, uint8_t y)
{
    CurrentX = x;
    CurrentY = y;
}

/**
 * @brief Draw one character into the local framebuffer.
 * @param ch Character to draw.
 * @param Font Requested font size; wider fonts are rendered at 2x scale.
 * @param color Foreground color.
 * @return The drawn character, or 0 if it does not fit on the screen.
 */
char SSD1306_WriteChar(char ch, FontDef Font, SSD1306_COLOR color)
{
    const uint8_t *glyph = SSD1306_GetGlyph(ch);
    uint8_t scale_x = 1;
    uint8_t scale_y = 1;

    if (Font.Width >= 11)
    {
        scale_x = 2;
        scale_y = 2;
    }

    uint8_t char_width  = 6 * scale_x;
    uint8_t char_height = 8 * scale_y;

    if ((CurrentX + char_width) > SSD1306_WIDTH ||
        (CurrentY + char_height) > SSD1306_HEIGHT)
        return 0;

    for (uint8_t col = 0; col < 5; col++)
    {
        for (uint8_t row = 0; row < 7; row++)
        {
            SSD1306_COLOR pixel = ((glyph[col] >> row) & 0x01) ? color :
                                  (color == White ? Black : White);

            for (uint8_t dx = 0; dx < scale_x; dx++)
            {
                for (uint8_t dy = 0; dy < scale_y; dy++)
                {
                    SSD1306_DrawPixel(CurrentX + col * scale_x + dx,
                                      CurrentY + row * scale_y + dy,
                                      pixel);
                }
            }
        }
    }

    CurrentX += char_width;
    return ch;
}

/**
 * @brief Draw a null-terminated string into the local framebuffer.
 * @param str String to draw.
 * @param Font Requested font size.
 * @param color Foreground color.
 * @return 0 on success, or the first character that could not be drawn.
 */
char SSD1306_WriteString(const char *str, FontDef Font, SSD1306_COLOR color)
{
    while (*str)
    {
        if (SSD1306_WriteChar(*str, Font, color) == 0)
            return *str;

        str++;
    }

    return 0;
}

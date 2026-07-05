#include "fonts.h"

/*
 * 这里只保留本项目需要的字符：
 * 数字 0-9、冒号、短横线、空格和大写字母 HELLO。
 * 字模由 ssd1306.c 内部的小型5x7字符表负责。
 */
FontDef Font_7x10  = {7, 10, 0};
FontDef Font_11x18 = {11, 18, 0};
#pragma once
#ifdef __cplusplus
extern "C" {
#endif

#include "../kernel.h"
extern uint8_t* fb_addr;
extern uint32_t fb_pitch;
extern uint32_t fb_width;
extern uint32_t fb_height;
extern uint8_t  fb_bpp;
extern uint32_t cursor_x;
extern uint32_t cursor_y;
void draw_char(uint32_t x, uint32_t y, char c, uint32_t fg_color, uint32_t bg_color);
void put_pixel(uint32_t x, uint32_t y, uint32_t color);
void printf(string str, uint32_t color);
void printfEx(string str, uint32_t color, int x, int y, uint32_t bg_color, uint32_t addreass);
void put_pixelEx(uint32_t x, uint32_t y, uint32_t color, uint32_t addreass);
void printfchar(char str, uint32_t color);
void clear();
#ifdef __cplusplus
}
#endif
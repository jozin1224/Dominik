
#include "text.h"
uint8_t* fb_addr = 0;
uint32_t fb_pitch = 0;
uint32_t fb_width = 0;
uint32_t fb_height = 0;
uint8_t  fb_bpp = 0;

uint32_t cursor_x = 0;
uint32_t cursor_y = 0;

void put_pixel(uint32_t x, uint32_t y, uint32_t color) {
    if (x >= fb_width || y >= fb_height) return;

    uint32_t bytes_per_pixel = fb_bpp / 8;
    uint8_t* pixel_offset = fb_addr + (y * fb_pitch) + (x * bytes_per_pixel);

    *(uint32_t*)pixel_offset = color;
}

void put_pixelEx(uint32_t x, uint32_t y, uint32_t color, uint32_t addreass) {
    if (x >= fb_width || y >= fb_height) return;

    uint32_t bytes_per_pixel = fb_bpp / 8;
    uint8_t* pixel_offset = (uint8_t*)addreass + (y * fb_pitch) + (x * bytes_per_pixel);

    *(uint32_t*)pixel_offset = color;
}



void draw_char(uint32_t x, uint32_t y, char c, uint32_t fg_color, uint32_t bg_color) {
    for (int row = 0; row < 8; row++) {
        uint8_t line = font8x8_basic[(uint8_t)c][row];
        for (int col = 0; col < 8; col++) {            
            if (line & (0x1 << col)) {
                put_pixel(x + col, y + row, fg_color);
            } else {
                put_pixel(x + col, y + row, bg_color);
            }
        }
    }
}

void draw_charEx(uint32_t x, uint32_t y, char c, uint32_t fg_color, uint32_t bg_color, uint32_t addreass) {
    for (int row = 0; row < 16; row++) {
        uint8_t line = font8x8_basic[(uint8_t)c][row];
        for (int col = 0; col < 8; col++) {            
            if (line & (0x80 >> col)) {
                put_pixelEx(x + col, y + row, fg_color, addreass);
            } else {
                put_pixelEx(x + col, y + row, bg_color, addreass);
            }
        }
    }
}

void clear() {
    for (int x = 0; x < fb_width; x++) {
        for (int y = 0; y < fb_height; y++) {
            put_pixel(x, y, 0x000000);
            cursor_x = 0;
            cursor_y = 0;
        }
        
    }
}

void printfchar(char str, uint32_t color) {

        if (str == '\n') {
            cursor_x = 0;       
            cursor_y += 9;     
            return;
        }
        if (str == '\b') {
            if (cursor_x == 0 && cursor_y >= 17 && fb_width >= 9) {
                cursor_y -= 17;
                cursor_x = ((fb_width - 9) / 9) * 9;
            }
            if (cursor_x >= 9) {
                cursor_x -= 9;
                draw_char(cursor_x, cursor_y, ' ', color, 0x000000);
            }
            return;
        }
        if (cursor_x >= (fb_width - 9 )) {
            cursor_x = 0; 
            cursor_y += 9; 
        }
        
        if (str != ' ') { draw_char(cursor_x, cursor_y, str, color, 0x000000); }
        cursor_x += 9;          
        if (cursor_y >= fb_height) {
            clear();
        }
    
}


void printf(string str, uint32_t color) {

    for (uint32_t i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            cursor_x = 0;       
            cursor_y += 9;     
            continue;
        }
        if (str[i] == '\b') {
            if (cursor_x == 0 && cursor_y >= 17 && fb_width >= 9) {
                cursor_y -= 17;
                cursor_x = ((fb_width - 9) / 9) * 9;
            }
            if (cursor_x >= 9) {
                cursor_x -= 9;
                draw_char(cursor_x, cursor_y, ' ', color, 0x000000);
            }
            continue;
        }
        if (cursor_x >= (fb_width - 9 )) {
            cursor_x = 0; 
            cursor_y += 9; 
        }
        
        if (str[i] != ' ') { draw_char(cursor_x, cursor_y, str[i], color, 0x000000); }
        cursor_x += 9;          
        if (cursor_y >= fb_height) {
            clear();
        }
    }
}

void printfEx(string str, uint32_t color, int x, int y, uint32_t bg_color, uint32_t addreass) {
    cursor_x = x;
    cursor_y = y;

    for (uint32_t i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            cursor_x = 0;       
            cursor_y += 9;     
            continue;
        }
        if (cursor_x >= (fb_width - 9 )) {
            cursor_x = 0; 
            cursor_y += 9; 
        }
        
        if (str[i] != ' ') { draw_charEx(cursor_x, cursor_y, str[i], color, bg_color, addreass); }
        cursor_x += 9;          
        if (cursor_y >= fb_height) {
            clear();
        }
    }
}
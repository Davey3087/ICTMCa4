#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

#define lcd_y_max 240
#define lcd_x_max 320
#define lcd_y_min 0
#define lcd_x_min 0

void display_init(void);
void display_draw_circle(int16_t x, int16_t y, int16_t radius);
void display_erase_circle(int16_t x, int16_t y, int16_t radius);
void display_draw_text(int16_t x, int16_t y, const char *text, uint8_t size);
void display_draw_rect(int16_t x, int16_t y, int16_t width, int16_t height);

#endif
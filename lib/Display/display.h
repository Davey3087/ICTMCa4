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

void clear_display(void);

void display_draw_rect(int16_t x, int16_t y, int16_t w, int16_t h);
void display_erase_rect(int16_t x, int16_t y, int16_t w, int16_t h);
void display_fill_rect(int16_t x, int16_t y, int16_t w, int16_t h);

void display_draw_text(int16_t x, int16_t y, uint8_t size, const char *text);
void display_draw_text_inverted(int16_t x, int16_t y, uint8_t size, const char *text);

void display_draw_fast_h_line(int16_t x, int16_t y, int16_t w);
void display_erase_fast_h_line(int16_t x, int16_t y, int16_t w);
void display_draw_fast_v_line(int16_t x, int16_t y, int16_t h);
void display_erase_fast_v_line(int16_t x, int16_t y, int16_t h);

void display_draw_triangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2);

#endif
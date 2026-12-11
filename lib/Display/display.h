#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

#define LCD_Y_MAX   (240)
#define LCD_X_MAX   (320)
#define LCD_Y_MIN   (0)
#define LCD_X_MIN   (0)

void display_init(void);

void display_draw_circle(int16_t pos_x_u16, int16_t pos_y_u16, int16_t radius_u16);
void display_erase_circle(int16_t pos_x_u16, int16_t pos_y_u16, int16_t radius_u16);

void clear_display(void);

void display_draw_rect(int16_t pos_x_u16, int16_t pos_y_u16, int16_t width_u16, int16_t height_u16);
void display_erase_rect(int16_t pos_x_u16, int16_t pos_y_u16, int16_t width_u16, int16_t height_u16);
void display_fill_rect(int16_t pos_x_u16, int16_t pos_y_u16, int16_t width_u16, int16_t height_u16);

void display_draw_text(int16_t pos_x_u16, int16_t pos_y_u16, uint8_t size_u8, const char *p_text);
void display_draw_text_inverted(int16_t pos_x_u16, int16_t pos_y_u16, uint8_t size_u8, const char *p_text);

void display_draw_fast_h_line(int16_t pos_x_u16, int16_t pos_y_u16, int16_t width_u16);
void display_erase_fast_h_line(int16_t pos_x_u16, int16_t pos_y_u16, int16_t width_u16);
void display_draw_fast_v_line(int16_t pos_x_u16, int16_t pos_y_u16, int16_t height_u16);
void display_erase_fast_v_line(int16_t pos_x_u16, int16_t pos_y_u16, int16_t height_u16);

void display_draw_triangle(int16_t pos_x0_u16, int16_t pos_y0_u16,
                           int16_t pos_x1_u16, int16_t pos_y1_u16,
                           int16_t pos_x2_u16, int16_t pos_y2_u16);

#endif /* DISPLAY_H */
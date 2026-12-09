#include <Adafruit_ILI9341.h>
#include <Adafruit_GFX.h>
#include "display.h"

#define lcd_pin_cs 10U
#define lcd_pin_dc 9U
#define lcd_rotation 1U

#define background_color ILI9341_WHITE
#define foreground_color ILI9341_BLACK

static Adafruit_ILI9341 tft(lcd_pin_cs, lcd_pin_dc);

void display_init(void)
{
    tft.begin();
    tft.setRotation(lcd_rotation);
    tft.fillScreen(background_color);
}

void display_draw_circle(int16_t x, int16_t y, int16_t radius)
{
    tft.drawCircle(x, y, radius, foreground_color);
}

void display_erase_circle(int16_t x, int16_t y, int16_t radius)
{
    tft.drawCircle(x, y, radius, background_color);
}

void clear_display(void)
{
    tft.fillScreen(background_color);
}

void display_draw_rect(int16_t x, int16_t y, int16_t w, int16_t h)
{
    tft.drawRect(x, y, w, h, foreground_color);
}

void display_erase_rect(int16_t x, int16_t y, int16_t w, int16_t h)
{
    tft.fillRect(x, y, w, h, background_color);
}

void display_fill_rect(int16_t x, int16_t y, int16_t w, int16_t h)
{
    tft.fillRect(x, y, w, h, foreground_color);
}

void display_draw_text(int16_t x, int16_t y, uint8_t size, const char *text)
{
    tft.setCursor(x, y);
    tft.setTextColor(foreground_color);
    tft.setTextSize(size);
    tft.print(text);
}

void display_draw_text_inverted(int16_t x, int16_t y, uint8_t size, const char *text)
{
    tft.setCursor(x, y);
    tft.setTextColor(background_color);
    tft.setTextSize(size);
    tft.print(text);
}

void display_draw_fast_h_line(int16_t x, int16_t y, int16_t w)
{
    tft.drawFastHLine(x, y, w, foreground_color);
}

void display_erase_fast_h_line(int16_t x, int16_t y, int16_t w)
{
    tft.drawFastHLine(x, y, w, background_color);
}

void display_draw_fast_v_line(int16_t x, int16_t y, int16_t h)
{
    tft.drawFastVLine(x, y, h, foreground_color);
}

void display_erase_fast_v_line(int16_t x, int16_t y, int16_t h)
{
    tft.drawFastVLine(x, y, h, background_color);
}

void display_draw_triangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2)
{
    tft.drawTriangle(x0, y0, x1, y1, x2, y2, foreground_color);
}
#include <Adafruit_ILI9341.h>
#include <Adafruit_GFX.h>
#include "display.h"

#define lcd_pin_cs 10U
#define lcd_pin_dc 9U
#define lcd_rotation 1U

#define background_color ILI9341_BLACK
#define foreground_color ILI9341_WHITE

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

void display_draw_text(int16_t x, int16_t y, const char *text, uint8_t size)
{
    tft.setCursor(x, y);
    tft.setTextColor(foreground_color, background_color);
    tft.setTextSize(size);
    tft.print(text);
}

void display_draw_rect(int16_t x, int16_t y, int16_t width, int16_t height)
{
    tft.drawRect(x, y, width, height, foreground_color);
}
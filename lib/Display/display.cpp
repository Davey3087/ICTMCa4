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

void clear_display(void)
{
    tft.fillScreen(background_color);
}

void display_draw_rect(int16_t x, int16_t y, int16_t w, int16_t h)
{
    tft.drawRect(x, y, w, h, foreground_color);
}

void display_draw_text_centered(uint8_t size, const char *text)
{
    int16_t x1, y1;
    uint16_t w, h;

    tft.setTextSize(size);
    tft.setTextColor(foreground_color, background_color);
    tft.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);

    int16_t x = (lcd_x_max - w) / 2;
    int16_t y = (lcd_y_max - h) / 2;

    tft.setCursor(x, y);

    tft.print(text);
}
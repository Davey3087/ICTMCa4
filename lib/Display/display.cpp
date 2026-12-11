/** @file display.cpp
 *
 * @brief Wrapper around Adafruit driver
 */

#include <Adafruit_ILI9341.h>
#include <Adafruit_GFX.h>
#include "display.h"

#define LCD_PIN_CS          (10U)
#define LCD_PIN_DC          (9U)
#define LCD_ROTATION        (1U)

#define BACKGROUND_COLOR    ILI9341_WHITE
#define FOREGROUND_COLOR    ILI9341_BLACK

static Adafruit_ILI9341 tft(LCD_PIN_CS, LCD_PIN_DC);

/*!
 * @brief Start the display in landscape and clear it
 */
void display_init(void)
{
    tft.begin();
    tft.setRotation(LCD_ROTATION);
    tft.fillScreen(BACKGROUND_COLOR);
}

void display_draw_circle(int16_t pos_x_u16, int16_t pos_y_u16, int16_t radius_u16)
{
    tft.drawCircle(pos_x_u16, pos_y_u16, radius_u16, FOREGROUND_COLOR);
}

void display_erase_circle(int16_t pos_x_u16, int16_t pos_y_u16, int16_t radius_u16)
{
    tft.drawCircle(pos_x_u16, pos_y_u16, radius_u16, BACKGROUND_COLOR);
}

void clear_display(void)
{
    tft.fillScreen(BACKGROUND_COLOR);
}

void display_draw_rect(int16_t pos_x_u16, int16_t pos_y_u16, int16_t width_u16, int16_t height_u16)
{
    tft.drawRect(pos_x_u16, pos_y_u16, width_u16, height_u16, FOREGROUND_COLOR);
}

void display_erase_rect(int16_t pos_x_u16, int16_t pos_y_u16, int16_t width_u16, int16_t height_u16)
{
    tft.fillRect(pos_x_u16, pos_y_u16, width_u16, height_u16, BACKGROUND_COLOR);
}

void display_fill_rect(int16_t pos_x_u16, int16_t pos_y_u16, int16_t width_u16, int16_t height_u16)
{
    tft.fillRect(pos_x_u16, pos_y_u16, width_u16, height_u16, FOREGROUND_COLOR);
}

void display_draw_text(int16_t pos_x_u16, int16_t pos_y_u16, uint8_t size_u8, const char *p_text)
{
    tft.setCursor(pos_x_u16, pos_y_u16);
    tft.setTextColor(FOREGROUND_COLOR);
    tft.setTextSize(size_u8);
    tft.print(p_text);
}

void display_draw_text_inverted(int16_t pos_x_u16, int16_t pos_y_u16, uint8_t size_u8, const char *p_text)
{
    tft.setCursor(pos_x_u16, pos_y_u16);
    tft.setTextColor(BACKGROUND_COLOR);
    tft.setTextSize(size_u8);
    tft.print(p_text);
}

void display_draw_fast_h_line(int16_t pos_x_u16, int16_t pos_y_u16, int16_t width_u16)
{
    tft.drawFastHLine(pos_x_u16, pos_y_u16, width_u16, FOREGROUND_COLOR);
}

void display_erase_fast_h_line(int16_t pos_x_u16, int16_t pos_y_u16, int16_t width_u16)
{
    tft.drawFastHLine(pos_x_u16, pos_y_u16, width_u16, BACKGROUND_COLOR);
}

void display_draw_fast_v_line(int16_t pos_x_u16, int16_t pos_y_u16, int16_t height_u16)
{
    tft.drawFastVLine(pos_x_u16, pos_y_u16, height_u16, FOREGROUND_COLOR);
}

void display_erase_fast_v_line(int16_t pos_x_u16, int16_t pos_y_u16, int16_t height_u16)
{
    tft.drawFastVLine(pos_x_u16, pos_y_u16, height_u16, BACKGROUND_COLOR);
}

void display_draw_triangle(int16_t pos_x0_u16, int16_t pos_y0_u16, 
                           int16_t pos_x1_u16, int16_t pos_y1_u16, 
                           int16_t pos_x2_u16, int16_t pos_y2_u16)
{
    tft.drawTriangle(pos_x0_u16, pos_y0_u16, 
                     pos_x1_u16, pos_y1_u16, 
                     pos_x2_u16, pos_y2_u16, 
                     FOREGROUND_COLOR);
}
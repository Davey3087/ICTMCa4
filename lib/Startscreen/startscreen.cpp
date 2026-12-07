#include <string.h>
#include "startscreen.h"
#include "display.h"

// Size of one character of the default font at text size 1
#define font_char_width 6U
#define font_char_height 8U

#define title_text "Treintris"
#define title_size 4U
#define title_y 25

#define role_label_text "Choose your role:"
#define role_label_size 2U
#define role_label_y 80

#define button_text_size 2U

#define button_text_size 2U

#define role_button_width 150
#define role_button_height 40
#define role_button_y 105
#define role_button_gap 6

#define start_button_text "Press (Z) to ready up!"
#define start_button_width 280
#define start_button_height 40
#define start_button_y 170

static int16_t get_text_width(const char *text, uint8_t size)
{
    return strlen(text) * font_char_width * size;
}

static void draw_centered_text(int16_t y, const char *text, uint8_t size)
{
    int16_t x = (lcd_x_max - get_text_width(text, size)) / 2;
    display_draw_text(x, y, size, text);
}

static void draw_button(int16_t x, int16_t y, int16_t width, int16_t height, const char *text)
{
    // Draw double border
    display_draw_rect(x, y, width, height);
    display_draw_rect(x + 1, y + 1, width - 2, height - 2);

    // Draw text in the center of the button
    int16_t text_x = x + (width - get_text_width(text, button_text_size)) / 2;
    int16_t text_y = y + (height - font_char_height * button_text_size) / 2;
    display_draw_text(text_x, text_y, button_text_size, text);
}

void startscreen_init(void)
{
    // Draw title
    draw_centered_text(title_y, title_text, title_size);

    // Draw role selection
    draw_centered_text(role_label_y, role_label_text, role_label_size);

    // Center the two equally sized role buttons as a pair
    int16_t jake_button_x = (lcd_x_max - (2 * role_button_width + role_button_gap)) / 2;
    int16_t conductor_button_x = jake_button_x + role_button_width + role_button_gap;

    draw_button(jake_button_x, role_button_y, role_button_width, role_button_height, "Jake");
    draw_button(conductor_button_x, role_button_y, role_button_width, role_button_height, "Routeplanner");

    // Draw start button, centered
    int16_t start_button_x = (lcd_x_max - start_button_width) / 2;
    draw_button(start_button_x, start_button_y, start_button_width, start_button_height, start_button_text);
}
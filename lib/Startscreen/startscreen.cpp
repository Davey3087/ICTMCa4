#include <string.h>
#include "startscreen.h"
#include "display.h"
#include "nunchuk.h"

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

#define role_button_width 150
#define role_button_height 40
#define role_button_y 105
#define role_button_gap 6

// Hover outline drawn around the button the joystick is on (fits inside the gap)
#define hover_outline_offset 3
#define hover_outline_thickness 2

#define jake_button_text "Jake"
#define routeplanner_button_text "Routeplanner"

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

static Role_t selected_role = ROLE_NONE;
static Role_t hovered_role = ROLE_JAKE;

static void draw_button(int16_t x, int16_t y, int16_t width, int16_t height, const char *text, bool selected)
{
    int16_t text_x = x + (width - get_text_width(text, button_text_size)) / 2;
    int16_t text_y = y + (height - font_char_height * button_text_size) / 2;

    if (selected)
    {
        // Black button with white text
        display_fill_rect(x, y, width, height);
        display_draw_text_inverted(text_x, text_y, button_text_size, text);
    }
    else
    {
        // Clear any previous fill, then draw double border with black text
        display_erase_rect(x, y, width, height);
        display_draw_rect(x, y, width, height);
        display_draw_rect(x + 1, y + 1, width - 2, height - 2);
        display_draw_text(text_x, text_y, button_text_size, text);
    }
}

static int16_t get_role_button_x(Role_t role)
{
    // Center the two equally sized role buttons as a pair
    int16_t jake_button_x = (lcd_x_max - (2 * role_button_width + role_button_gap)) / 2;

    if (role == ROLE_ROUTEPLANNER)
    {
        return jake_button_x + role_button_width + role_button_gap;
    }
    return jake_button_x;
}

static void draw_hover_outline(Role_t role, bool visible)
{
    int16_t x = get_role_button_x(role);

    for (int16_t i = 0; i < hover_outline_thickness; i++)
    {
        int16_t offset = hover_outline_offset - i;
        int16_t ox = x - offset;
        int16_t oy = role_button_y - offset;
        int16_t ow = role_button_width + 2 * offset;
        int16_t oh = role_button_height + 2 * offset;

        if (visible)
        {
            display_draw_fast_h_line(ox, oy, ow);
            display_draw_fast_h_line(ox, oy + oh - 1, ow);
            display_draw_fast_v_line(ox, oy, oh);
            display_draw_fast_v_line(ox + ow - 1, oy, oh);
        }
        else
        {
            display_erase_fast_h_line(ox, oy, ow);
            display_erase_fast_h_line(ox, oy + oh - 1, ow);
            display_erase_fast_v_line(ox, oy, oh);
            display_erase_fast_v_line(ox + ow - 1, oy, oh);
        }
    }
}

static void draw_role_button(Role_t role)
{
    const char *text = (role == ROLE_JAKE) ? jake_button_text : routeplanner_button_text;
    draw_button(get_role_button_x(role), role_button_y, role_button_width, role_button_height,
                text, selected_role == role);
}

void startscreen_init(void)
{
    selected_role = ROLE_NONE;
    hovered_role = ROLE_JAKE;

    // Draw title
    draw_centered_text(title_y, title_text, title_size);

    // Draw role selection
    draw_centered_text(role_label_y, role_label_text, role_label_size);
    draw_role_button(ROLE_JAKE);
    draw_role_button(ROLE_ROUTEPLANNER);
    draw_hover_outline(hovered_role, true);

    // Draw start button, centered
    int16_t start_button_x = (lcd_x_max - start_button_width) / 2;
    draw_button(start_button_x, start_button_y, start_button_width, start_button_height, start_button_text, false);
}

void startscreen_update(void)
{
    // Joystick left/right moves the hover outline between the role buttons
    int8_t x_delta = nunchuk_get_x_delta();
    Role_t new_hovered_role = hovered_role;

    if (x_delta < 0)
    {
        new_hovered_role = ROLE_JAKE;
    }
    else if (x_delta > 0)
    {
        new_hovered_role = ROLE_ROUTEPLANNER;
    }

    if (new_hovered_role != hovered_role)
    {
        draw_hover_outline(hovered_role, false);
        draw_hover_outline(new_hovered_role, true);
        hovered_role = new_hovered_role;
    }

    // C button selects the hovered role
    if (nunchuk_is_c_button_pressed() && (selected_role != hovered_role))
    {
        Role_t previous_role = selected_role;
        selected_role = hovered_role;

        if (previous_role != ROLE_NONE)
        {
            draw_role_button(previous_role);
        }
        draw_role_button(selected_role);
    }
}

Role_t startscreen_get_role(void)
{
    return selected_role;
}

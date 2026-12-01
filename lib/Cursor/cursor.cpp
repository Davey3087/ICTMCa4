#include "cursor.h"
#include "nunchuk.h"
#include "display.h"

#define cursor_step_size 10
#define cursor_radius 10
#define cursor_startx 160
#define cursor_starty 120

static int16_t cursor_pos_x = cursor_startx;
static int16_t cursor_pos_y = cursor_starty;

static int16_t clamp(int16_t value, int16_t min, int16_t max)
{
    if (value < min)
    {
        return min;
    }
    else if (value > max)
    {
        return max;
    }
    else
    {
        return value;
    }
}

void cursor_init(void)
{
    // Draw initial cursor position
    display_draw_circle(cursor_pos_x, cursor_pos_y, cursor_radius);
}

void cursor_update(void)
{
    int16_t new_cursor_pos_x = cursor_pos_x + nunchuk_get_x_delta() * cursor_step_size;
    int16_t new_cursor_pos_y = cursor_pos_y + nunchuk_get_y_delta() * cursor_step_size;

    new_cursor_pos_x = clamp(new_cursor_pos_x, cursor_radius, lcd_x_max - cursor_radius);
    new_cursor_pos_y = clamp(new_cursor_pos_y, cursor_radius, lcd_y_max - cursor_radius);

    if ((cursor_pos_x != new_cursor_pos_x) || (cursor_pos_y != new_cursor_pos_y))
    {
        // Erase old cursor position
        display_erase_circle(cursor_pos_x, cursor_pos_y, cursor_radius);

        // Draw new cursor position
        display_draw_circle(new_cursor_pos_x, new_cursor_pos_y, cursor_radius);

        // Update cursor position
        cursor_pos_x = new_cursor_pos_x;
        cursor_pos_y = new_cursor_pos_y;
    }
}
#include <Arduino.h>
#include "gameover.h"
#include "display.h"

#define gameover_text_size 5U
#define gameover_text "GAME OVER"
#define gameover_border_margin 10U
#define gameover_serial_command "gameover"

static uint8_t serial_buffer_index = 0;

void gameover_show(void)
{
    // Clear display
    clear_display();

    // Draw border around screen (2px)
    display_draw_rect(lcd_x_min + gameover_border_margin, lcd_y_min + gameover_border_margin,
                      lcd_x_max - 2 * gameover_border_margin, lcd_y_max - 2 * gameover_border_margin);

    // Display game over text centered on screen
    display_draw_text_centered(gameover_text_size, gameover_text);
}

bool gameover_check_serial_input(void)
{
    const char command[] = gameover_serial_command;
    const uint8_t command_length = sizeof(command) - 1;

    while (Serial.available() > 0)
    {
        char incoming_char = Serial.read();

        if (incoming_char == command[serial_buffer_index])
        {
            serial_buffer_index++;
        }
        else if (incoming_char == command[0])
        {
            serial_buffer_index = 1;
        }
        else
        {
            serial_buffer_index = 0;
        }

        if (serial_buffer_index >= command_length)
        {
            serial_buffer_index = 0;
            return true;
        }
    }
    return false;
}
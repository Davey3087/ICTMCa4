#include <Arduino.h>
#include <stdio.h>
#include <string.h>
#include "score.h"
#include "gameover.h"
#include "display.h"

#define gameover_serial_command "gameover"

// Game Over
#define gameover_text "GAME OVER"
#define gameover_text_size 3U
#define gameover_text_x 79
#define gameover_text_y 55

// Score this round
#define gameover_score_format "Score this round: %u"
#define gameover_score_text_y 98

// Highscore
#define gameover_highscore_format "Highscore: %u"
#define gameover_highscore_text_y 125

#define gameover_score_text_size 2U
#define gameover_char_width 6U
#define gameover_line_length 32U

// Continue
#define continue_x 80
#define continue_y 153
#define continue_w 160
#define continue_h 30
#define continue_shadow 3

#define continue_text "Press (Z) to continue"
#define continue_text_size 1U
#define continue_text_x 97
#define continue_text_y 164

static uint8_t serial_buffer_index = 0;

void gameover_show(void)
{
    // Used for centering text on display
    char line[gameover_line_length];
    int16_t x;

    // Clear display
    clear_display();

    // Draw GAME OVER
    display_draw_text(gameover_text_x, gameover_text_y, gameover_text_size, gameover_text);

    // Draw score
    snprintf(line, sizeof(line), gameover_score_format, score_get());
    x = (lcd_x_max - strlen(line) * gameover_char_width * gameover_score_text_size) / 2;
    display_draw_text(x, gameover_score_text_y, gameover_score_text_size, line);

    // Draw highscore
    snprintf(line, sizeof(line), gameover_highscore_format, score_get_highscore());
    x = (lcd_x_max - strlen(line) * gameover_char_width * gameover_score_text_size) / 2;
    display_draw_text(x, gameover_highscore_text_y, gameover_score_text_size, line);

    // Draw button
    display_draw_rect(continue_x, continue_y, continue_w, continue_h);
    display_draw_text(continue_text_x, continue_text_y, continue_text_size, continue_text);

    // Draw button shadow
    display_fill_rect(continue_x + continue_w, continue_y + continue_shadow, continue_shadow, continue_h);
    display_fill_rect(continue_x + continue_shadow, continue_y + continue_h, continue_w, continue_shadow);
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
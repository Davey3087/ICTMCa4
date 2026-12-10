#include <Arduino.h>
#include <stdio.h>
#include <string.h>
#include "score.h"
#include "game_over.h"
#include "display.h"
#include "nunchuk.h"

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
static bool b_last_z_button_state = true;

void gameover_show(void)
{
     // Reset button state to prevent accidental continue
    b_last_z_button_state = true;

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

bool gameover_check_z_button(void)
{
    bool z_button_state = nunchuk_is_z_button_pressed();
    bool z_button_pressed = (z_button_state && !b_last_z_button_state);
    b_last_z_button_state = z_button_state;
    return z_button_pressed;
}
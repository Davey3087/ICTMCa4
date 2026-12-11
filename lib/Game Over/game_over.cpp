/** @file game_over.cpp
 *
 * @brief Game over screen with the score of this round, the high score and
 *        a continue button
 */

#include <Arduino.h>
#include <stdio.h>
#include <string.h>
#include "score.h"
#include "game_over.h"
#include "display.h"
#include "nunchuk.h"

// Game Over
#define GAME_OVER_TEXT              ("GAME OVER")
#define GAME_OVER_TEXT_SIZE         (3U)
#define GAME_OVER_TEXT_X            (79)
#define GAME_OVER_TEXT_Y            (55)

// Score this round
#define GAME_OVER_SCORE_FORMAT      ("Score this round: %u")
#define GAME_OVER_SCORE_TEXT_Y      (98)

// Highscore
#define GAME_OVER_HIGHSCORE_FORMAT  ("Highscore: %u")
#define GAME_OVER_HIGHSCORE_TEXT_Y  (125)

#define GAME_OVER_SCORE_TEXT_SIZE   (2U)
#define GAME_OVER_CHAR_WIDTH        (6U)
#define gameover_line_length        (32U)

// Continue
#define CONTINUE_X                  (80)
#define CONTINUE_Y                  (153)
#define CONTINUE_W                  (160)
#define CONTINUE_H                  (30)
#define CONTINUE_SHADOW             (3)

#define CONTINUE_TEXT               ("Press (Z) to continue")
#define CONTINUE_TEXT_SIZE          (1U)
#define CONTINUE_TEXT_X             (97)
#define CONTINUE_TEXT_Y             (164)

static uint8_t serial_buffer_index_u8 = 0;
static bool b_last_z_button_state = true;

/*!
 * @brief Clear the screen and draw the game over screen
 */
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
    display_draw_text(GAME_OVER_TEXT_X, GAME_OVER_TEXT_Y, GAME_OVER_TEXT_SIZE, GAME_OVER_TEXT);

    // Draw score
    snprintf(line, sizeof(line), GAME_OVER_SCORE_FORMAT, score_get());
    x = (LCD_X_MAX - strlen(line) * GAME_OVER_CHAR_WIDTH * GAME_OVER_SCORE_TEXT_SIZE) / 2;
    display_draw_text(x, GAME_OVER_SCORE_TEXT_Y, GAME_OVER_SCORE_TEXT_SIZE, line);

    // Draw highscore
    snprintf(line, sizeof(line), GAME_OVER_HIGHSCORE_FORMAT, score_get_highscore());
    x = (LCD_X_MAX - strlen(line) * GAME_OVER_CHAR_WIDTH * GAME_OVER_SCORE_TEXT_SIZE) / 2;
    display_draw_text(x, GAME_OVER_HIGHSCORE_TEXT_Y, GAME_OVER_SCORE_TEXT_SIZE, line);

    // Draw button
    display_draw_rect(CONTINUE_X, CONTINUE_Y, CONTINUE_W, CONTINUE_H);
    display_draw_text(CONTINUE_TEXT_X, CONTINUE_TEXT_Y, CONTINUE_TEXT_SIZE, CONTINUE_TEXT);

    // Draw button shadow
    display_fill_rect(CONTINUE_X + CONTINUE_W, CONTINUE_Y + CONTINUE_SHADOW, CONTINUE_SHADOW, CONTINUE_H);
    display_fill_rect(CONTINUE_X + CONTINUE_SHADOW, CONTINUE_Y + CONTINUE_H, CONTINUE_W, CONTINUE_SHADOW);
}

/*!
 * @brief True only on the update in which Z goes from released to pressed
 */
bool gameover_check_z_button(void)
{
    bool z_button_state = nunchuk_is_z_button_pressed();
    bool z_button_pressed = (z_button_state && !b_last_z_button_state);
    b_last_z_button_state = z_button_state;
    return z_button_pressed;
}
/** @file jake_ui.cpp
 *
 * @brief Side panel and player label shown in lanes
 */

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "jake_ui.h"
#include "display.h"
#include "score.h"
#include "jake.h"

// Size of one character of the default font at text size 1
#define FONT_CHAR_WIDTH         (6U)
#define FONT_CHAR_HEIGHT        (8)

// Score box
#define SCORE_BOX_X             (235)
#define SCORE_BOX_Y             (5)
#define SCORE_BOX_WIDTH         (80)
#define SCORE_BOX_HEIGHT        (60)

#define HIGHSCORE_LABEL_X       (240)
#define HIGHSCORE_LABEL_Y       (9)
#define HIGHSCORE_VALUE_X       (240)
#define HIGHSCORE_VALUE_Y       (18)
#define SCORE_LABEL_X           (240)
#define SCORE_LABEL_Y           (37)
#define SCORE_VALUE_X           (240)
#define SCORE_VALUE_Y           (46)
#define SCORE_TEXT_SIZE         (1U)

// 65535
#define SCORE_BUFFER_LENGTH     (8U)

// Selected power-up box
#define POWER_UP_BOX_X          (235)
#define POWER_UP_BOX_Y          (70)
#define POWER_UP_BOX_WIDTH      (80)
#define POWER_UP_BOX_HEIGHT     (60)

// Tempus power-up: circle icon, name and amount
#define TEMPUS_CIRCLE_X         (255)
#define TEMPUS_CIRCLE_Y         (100)
#define TEMPUS_CIRCLE_RADIUS    (15)
#define TEMPUS_TEXT_X           (275)
#define TEMPUS_TEXT_Y           (91)
#define TEMPUS_AMOUNT_X         (275)
#define TEMPUS_AMOUNT_Y         (101)

// Might power-up: star icon, name and amount
#define STAR_UP_X0              (255)
#define STAR_UP_Y0              (150)
#define STAR_UP_X1              (242)
#define STAR_UP_Y1              (173)
#define STAR_UP_X2              (268)
#define STAR_UP_Y2              (173)
#define STAR_DOWN_X0            (255)
#define STAR_DOWN_Y0            (180)
#define STAR_DOWN_X1            (242)
#define STAR_DOWN_Y1            (157)
#define STAR_DOWN_X2            (268)
#define STAR_DOWN_Y2            (157)
#define MIGHT_TEXT_X            (275)
#define MIGHT_TEXT_Y            (156)
#define MIGHT_AMOUNT_X          (275)
#define MIGHT_AMOUNT_Y          (166)

#define POWER_UP_TEXT_SIZE      (1U)

// Player label in the lanes
#define PLAYER_TEXT_Y           (220)
#define PLAYER_TEXT_SIZE        (1U)
#define PLAYER_MAX_TEXT_WIDTH   (24)
#define LANE_ZERO_CENTER_X      (27)
#define LANE_STEP_X             (44)
#define PLAYER_MIN_POSITION     (0)
#define PLAYER_MAX_POSITION     (4)

// No label has been drawn yet
#define NO_POSITION             (-1)

static int8_t previous_position_u8 = NO_POSITION;

// Prototype
static int16_t jake_ui_lane_center_x(int8_t position_u8);

/*!
 * @brief Reset tabel
 */
void jake_ui_reset(void)
{
    previous_position_u8 = NO_POSITION;
}

/*!
 * @brief Draw the side panel: score box and power-ups.
 */
void jake_ui_draw(void)
{
    char line[SCORE_BUFFER_LENGTH];

    display_draw_rect(POWER_UP_BOX_X, POWER_UP_BOX_Y, POWER_UP_BOX_WIDTH,
                      POWER_UP_BOX_HEIGHT);
    display_draw_rect(SCORE_BOX_X, SCORE_BOX_Y, SCORE_BOX_WIDTH,
                      SCORE_BOX_HEIGHT);

    // High score label and value
    display_draw_text(HIGHSCORE_LABEL_X, HIGHSCORE_LABEL_Y, SCORE_TEXT_SIZE,
                      "HIGHSCORE:");
    (void)snprintf(line, sizeof(line), "%u", score_get_highscore());
    display_draw_text(HIGHSCORE_VALUE_X, HIGHSCORE_VALUE_Y, SCORE_TEXT_SIZE,
                      line);

    // Current score label and value
    display_draw_text(SCORE_LABEL_X, SCORE_LABEL_Y, SCORE_TEXT_SIZE,
                      "SCORE:");
    (void)snprintf(line, sizeof(line), "%u", score_get());
    display_draw_text(SCORE_VALUE_X, SCORE_VALUE_Y, SCORE_TEXT_SIZE, line);

    // Tempus power-up
    display_draw_circle(TEMPUS_CIRCLE_X, TEMPUS_CIRCLE_Y,
                        TEMPUS_CIRCLE_RADIUS);
    display_draw_text(TEMPUS_TEXT_X, TEMPUS_TEXT_Y, POWER_UP_TEXT_SIZE,
                      "TEMPUS");
    display_draw_text(TEMPUS_AMOUNT_X, TEMPUS_AMOUNT_Y, POWER_UP_TEXT_SIZE,
                      "3x");

    // Might power-up
    display_draw_triangle(STAR_UP_X0, STAR_UP_Y0, STAR_UP_X1, STAR_UP_Y1,
                          STAR_UP_X2, STAR_UP_Y2);
    display_draw_triangle(STAR_DOWN_X0, STAR_DOWN_Y0,
                          STAR_DOWN_X1, STAR_DOWN_Y1,
                          STAR_DOWN_X2, STAR_DOWN_Y2);
    display_draw_text(MIGHT_TEXT_X, MIGHT_TEXT_Y, POWER_UP_TEXT_SIZE,
                      "MIGHT");
    display_draw_text(MIGHT_AMOUNT_X, MIGHT_AMOUNT_Y, POWER_UP_TEXT_SIZE,
                      "1x");
}

/*!
 * @brief Draw a player label centred in a lane and erase it from the lane
 *        it was drawn in before
 */
void jake_ui_draw_player_position(int8_t position_i8, const char *p_label)
{
    if ((position_i8 >= PLAYER_MIN_POSITION) &&
        (position_i8 <= PLAYER_MAX_POSITION))
    {
        // At most 4 characters at size 1 (24 pixels), fits in an int16_t
        const int16_t text_width =
            (int16_t)(strlen(p_label) * FONT_CHAR_WIDTH * PLAYER_TEXT_SIZE);
        const int16_t text_x =
            jake_ui_lane_center_x(position_i8) - (text_width / 2);

        if (NO_POSITION != previous_position_u8)
        {
            // Erase the widest possible label in the previous lane
            const int16_t previous_x =
                jake_ui_lane_center_x(previous_position_u8) -
                (PLAYER_MAX_TEXT_WIDTH / 2);

            display_erase_rect(previous_x, PLAYER_TEXT_Y,
                               PLAYER_MAX_TEXT_WIDTH, FONT_CHAR_HEIGHT);
        }

        display_draw_text(text_x, PLAYER_TEXT_Y, PLAYER_TEXT_SIZE, p_label);
        previous_position_u8 = position_i8;
    }
}

/*!
 * @brief Draw the "Jake" label in Jake's current lane.
 */
void jake_ui_draw_jake_position(void)
{
    // Only redraw after a lane change, saves time and prevents flicker
    if (jake_get_position() != previous_position_u8)
    {
        jake_ui_draw_player_position(jake_get_position(), "Jake");
    }
}

/*!
 * @brief X coordinate of the middle of a lane.
 */
static int16_t jake_ui_lane_center_x(int8_t position_u8)
{
    return LANE_ZERO_CENTER_X + (position_u8 * LANE_STEP_X);
}
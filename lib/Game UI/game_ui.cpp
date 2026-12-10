/** @file game_ui.cpp
 *
 * @brief Draws the lane dividers and the lane lines at the
 *        bottom of each lane
 */

#include "game_ui.h"
#include "display.h"

#define LANE_DIVIDER_START_X    (0U)
#define LANE_DIVIDER_Y          (0U)
#define LANE_DIVIDER_WIDTH      (10U)
#define LANE_DIVIDER_HEIGHT     (240U)
#define LANE_DIVIDER_STEP_X     (44U)
#define LANE_DIVIDER_COUNT      (6U)

#define LANE_LINE_START_X       (15U)
#define LANE_LINE_Y             (230U)
#define LANE_LINE_LENGTH        (24U)
#define LANE_LINE_STEP_X        (44U)
#define LANE_LINE_COUNT         (5U)

/*!
 * @brief Draw the lane dividers and lane lines.
 */
void game_draw_ui()
{
    uint16_t lane_divider_x_position_u16 = LANE_DIVIDER_START_X;
    uint16_t lane_line_x_position_u16 = LANE_LINE_START_X;

    // Draw lane deviders
    for (uint8_t i = 0; i < LANE_DIVIDER_COUNT; i++)
    {
        display_draw_rect(lane_divider_x_position_u16, LANE_DIVIDER_Y, 
                          LANE_DIVIDER_WIDTH, LANE_DIVIDER_HEIGHT);
        lane_divider_x_position_u16 += LANE_DIVIDER_STEP_X;
    }

    // Draw lane lines
    for (uint8_t i = 0; i < LANE_LINE_COUNT; i++)
    {
        display_draw_fast_h_line(lane_line_x_position_u16, LANE_LINE_Y, LANE_LINE_LENGTH);
        lane_line_x_position_u16 += LANE_LINE_STEP_X;
    }
}

void game_draw_lines()
{
    uint16_t lane_line_x_position_u16 = LANE_LINE_START_X;

    // Draw lane lines
    for (uint8_t i = 0; i < LANE_LINE_COUNT; i++)
    {
        display_draw_fast_h_line(lane_line_x_position_u16, LANE_LINE_Y, LANE_LINE_LENGTH);
        lane_line_x_position_u16 += LANE_LINE_STEP_X;
    }
}
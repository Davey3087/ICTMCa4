#include "game_ui.h"
#include "display.h"

#define lane_devider_start_x_position 0U
#define lane_devider_y_position 0U
#define lane_devider_width 10U
#define lane_devider_height 240U
#define lane_devider_x_step_amount 44U
#define lane_devider_count 6U
#define lane_line_start_x_position 15U
#define lane_line_y_position 230U
#define lane_line_length 24U
#define lane_line_x_step_amount 44U
#define lane_line_count 5U

void draw_game_ui()
{
    uint16_t lane_devider_x_position = lane_devider_start_x_position;
    uint16_t lane_line_x_position = lane_line_start_x_position;

    // Draw lane deviders
    for (uint8_t i = 0; i < lane_devider_count; i++)
    {
        display_draw_rect(lane_devider_x_position, lane_devider_y_position, lane_devider_width, lane_devider_height);
        lane_devider_x_position += lane_devider_x_step_amount;
        
    }

    // Draw lane lines
    for (uint8_t i = 0; i < lane_line_count; i++)
    {
        display_draw_fast_h_line(lane_line_x_position, lane_line_y_position, lane_line_length);
        lane_line_x_position += lane_line_x_step_amount;
    }
}

void draw_lane_lines()
{
    uint16_t lane_line_x_position = lane_line_start_x_position;

    // Draw lane lines
    for (uint8_t i = 0; i < lane_line_count; i++)
    {
        display_draw_fast_h_line(lane_line_x_position, lane_line_y_position, lane_line_length);
        lane_line_x_position += lane_line_x_step_amount;
    }
}
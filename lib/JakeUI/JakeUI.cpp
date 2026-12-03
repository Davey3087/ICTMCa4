#include <stdio.h>
#include "JakeUI.h"
#include "display.h"
#include "score.h"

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
#define score_box_x_position 235U
#define score_box_y_position 5U
#define score_box_width 80U
#define score_box_height 60U
#define selected_power_up_box_x_position 235U
#define selected_power_up_box_y_position 70U
#define selected_power_up_box_width 80U
#define selected_power_up_box_height 60U
#define high_score_label_x_position 240U
#define high_score_label_y_position 9U
#define high_score_value_x_position 240U
#define high_score_value_y_position 18U
#define current_score_label_x_position 240U
#define current_score_label_y_position 37U
#define current_score_value_x_position 240U
#define current_score_value_y_position 46U
#define score_label_text_size 1U
#define score_value_text_size 1U
#define score_value_lenght 8U

void draw_jake_ui()
{

    uint16_t lane_devider_x_position = lane_devider_start_x_position;
    uint16_t lane_line_x_position = lane_line_start_x_position;

    for (uint8_t i = 0; i < lane_devider_count; i++)
    {
        display_draw_rect(lane_devider_x_position, lane_devider_y_position, lane_devider_width, lane_devider_height);
        lane_devider_x_position += lane_devider_x_step_amount;
        
    }

    for (uint8_t i = 0; i < lane_line_count; i++)
    {
        draw_fast_h_line(lane_line_x_position, lane_line_y_position, lane_line_length);
        lane_line_x_position += lane_line_x_step_amount;
    }

    display_draw_rect(score_box_x_position, score_box_y_position, score_box_width, score_box_height);
    display_draw_rect(selected_power_up_box_x_position, selected_power_up_box_y_position, selected_power_up_box_width, selected_power_up_box_height);

    char line[score_value_lenght];
    display_draw_text(high_score_label_x_position, high_score_label_y_position, score_label_text_size, "HIGHSCORE:");
    snprintf(line, sizeof(line), "%u", score_get_highscore());
    display_draw_text(high_score_value_x_position, high_score_value_y_position, score_value_text_size, line);
    
    display_draw_text(current_score_label_x_position, current_score_label_y_position, score_label_text_size, "SCORE:");
    snprintf(line, sizeof(line), "%u", score_get());
    display_draw_text(current_score_value_x_position, current_score_value_y_position, score_value_text_size, line);

}
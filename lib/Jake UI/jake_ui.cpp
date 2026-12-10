#include <stdio.h>
#include <string.h>
#include "JakeUI.h"
#include "display.h"
#include "score.h"
#include "JakePosition.h"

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
#define tempus_circle_x_position 255U
#define tempus_circle_y_position 100U
#define tempus_circle_radius 15U
#define tempus_text_x_position 275U
#define tempus_text_y_position 91U
#define tempus_text_size 1U
#define tempus_amount_text_x_position 275U
#define tempus_amount_text_y_position 101U
#define tempus_amount_text_size 1U
#define star_up_x0_position 255U
#define star_up_y0_position 150U
#define star_up_x1_position 242U
#define star_up_y1_position 173U
#define star_up_x2_position 268U
#define star_up_y2_position 173U
#define star_down_x0_position 255U
#define star_down_y0_position 180U
#define star_down_x1_position 242U
#define star_down_y1_position 157U
#define star_down_x2_position 268U
#define star_down_y2_position 157U
#define invincibility_label_x_position 275U
#define invincibility_label_y_position 156U
#define invincibility_count_x_position 275U
#define invincibility_count_y_position 166U
#define invincibility_text_size 1U
#define invincibility_count_text_size 1U
#define jake_start_y_position 220U
#define jake_text_size 1U
#define jake_step_amount 44U
#define lane_zero_center_x_position 27U
#define font_char_width 6U
#define jake_text_height 8U
#define player_max_text_width 24U
#define player_min_position 0
#define player_max_position 4

static int8_t previous_position = -1;

void reset_jake_ui(void)
{
    previous_position = -1;
}

void draw_jake_ui()
{

    // Draw selected power-up box
    display_draw_rect(selected_power_up_box_x_position, selected_power_up_box_y_position, selected_power_up_box_width, selected_power_up_box_height);

    // Draw score box 
    display_draw_rect(score_box_x_position, score_box_y_position, score_box_width, score_box_height);

    // Draw highscore and current high score value
    char line[score_value_lenght];
    display_draw_text(high_score_label_x_position, high_score_label_y_position, score_label_text_size, "HIGHSCORE:");
    snprintf(line, sizeof(line), "%u", score_get_highscore());
    display_draw_text(high_score_value_x_position, high_score_value_y_position, score_value_text_size, line);
    
    // Draw current score text and value
    display_draw_text(current_score_label_x_position, current_score_label_y_position, score_label_text_size, "SCORE:");
    snprintf(line, sizeof(line), "%u", score_get());
    display_draw_text(current_score_value_x_position, current_score_value_y_position, score_value_text_size, line);

    // Draw Tempus power-up icon, text, and amount
    display_draw_circle(tempus_circle_x_position, tempus_circle_y_position, tempus_circle_radius);
    display_draw_text(tempus_text_x_position, tempus_text_y_position, tempus_text_size, "TEMPUS");
    display_draw_text(tempus_amount_text_x_position, tempus_amount_text_y_position, tempus_amount_text_size, "3x");

    // Draw Might power-up icon, text, and amount
    display_draw_triangle(star_up_x0_position, star_up_y0_position, star_up_x1_position, star_up_y1_position, star_up_x2_position, star_up_y2_position);
    display_draw_triangle(star_down_x0_position, star_down_y0_position, star_down_x1_position, star_down_y1_position, star_down_x2_position, star_down_y2_position);
    display_draw_text(invincibility_label_x_position, invincibility_label_y_position, invincibility_text_size, "MIGHT");
    display_draw_text(invincibility_count_x_position, invincibility_count_y_position, invincibility_count_text_size, "1x");

}

void draw_player_position(int8_t current_position, const char *label)
{
    if (current_position < player_min_position || current_position > player_max_position)
    {
        return;
    }

    if (previous_position >= 0)
    {
        // Erase the widest possible label, centered in the previous lane
        int16_t previous_x = lane_zero_center_x_position + previous_position * jake_step_amount - player_max_text_width / 2;
        display_erase_rect(previous_x, jake_start_y_position, player_max_text_width, jake_text_height);
    }

    // Center the label in the current lane
    int16_t text_width = strlen(label) * font_char_width * jake_text_size;
    int16_t current_x = lane_zero_center_x_position + current_position * jake_step_amount - text_width / 2;
    display_draw_text(current_x, jake_start_y_position, jake_text_size, label);
    previous_position = current_position;
}

void draw_jake_position()
{
    draw_player_position(jake_position, "Jake");
}

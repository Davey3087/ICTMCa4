#ifndef JAKE_UI_H
#define JAKE_UI_H

#include <stdint.h>

void jake_ui_draw(void);
void jake_ui_draw_player_position(int8_t current_position, const char *label);
void jake_ui_draw_jake_position(void);
void jake_ui_reset(void);
int16_t jake_ui_lane_center_x(int8_t position_u8);

#endif
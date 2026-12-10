#ifndef JAKEUI_H
#define JAKEUI_H

#include <stdint.h>

void draw_jake_ui(void);
void draw_player_position(int8_t current_position, const char *label);
void draw_jake_position(void);
void reset_jake_ui(void);

#endif
#ifndef JAKE_UI_H
#define JAKE_UI_H

#include <stdint.h>

void jake_ui_draw(void);
void jake_ui_draw_player_position(int8_t position_i8, const char *p_label);
void jake_ui_draw_jake_position(void);
void jake_ui_reset(void);

#endif /* JAKE_UI_H */
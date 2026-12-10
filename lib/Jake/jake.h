#ifndef JAKE_POSITION_H
#define JAKE_POSITION_H

#include <stdint.h>

extern int8_t jake_position;

int8_t update_jake_position(void);
void display_jake_position(void);
void reset_jake_position(void);

#endif
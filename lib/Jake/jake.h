#ifndef JAKE_H
#define JAKE_H

#include <stdint.h>

extern int8_t jake_position_u8;

int8_t update_jake_position(void);
void reset_jake_position(void);
int8_t jake_get_position(void);

#endif
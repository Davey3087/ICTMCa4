#ifndef BRIGHTNESS_H
#define BRIGHTNESS_H

#include <stdint.h>

void brightness_init(void);
void brightness_set(uint8_t brightness_u8);
void brightness_update(void);

#endif /* BRIGHTNESS_H */
#ifndef BRIGHTNESS_H
#define BRIGHTNESS_H

#include <stdint.h>

void brightness_init(void);
void brightness_set(uint8_t brightness);
uint8_t read_potentiometer(void);
void read_brightness_from_potentiometer(void);

#endif
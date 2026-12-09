#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

void timer_init(void);
uint32_t timer_get_millis(void);

// 38kHz carrier for IR transmission
void ir_enable_carrier(void);
void ir_disable_carrier(void);
uint16_t getTickCounterProtocol();
#endif
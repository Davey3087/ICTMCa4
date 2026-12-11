#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

void timer_init(void);
uint32_t timer_get_millis(void);

// 38kHz carrier for IR transmission
void timer_enable_ir_carrier(void);
void timer_disable_ir_carrier(void);
uint16_t timer_get_protocol_ticks(void);

#endif /* TIMER_H */
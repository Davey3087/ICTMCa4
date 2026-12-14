#ifndef IR_SENDER_H
#define IR_SENDER_H

#include <stdbool.h>

void led_init(void);
void led_start_burst(void);
void led_send_one(void);
void led_send_zero(void);
void led_stop_burst(void);
bool led_is_busy(void);

bool ir_sender_start(const uint8_t *p_bits, uint8_t bit_count_u8);
void ir_sender_tick(void);

#endif /* IR_SENDER_H */
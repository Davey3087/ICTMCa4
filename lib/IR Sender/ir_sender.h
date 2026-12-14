#ifndef IR_SENDER_H
#define IR_SENDER_H

#include <stdbool.h>

void led_init(void);
void led_start_burst(void);
void led_send_one(void);
void led_send_zero(void);
void led_stop_burst(void);
bool led_is_busy(void);

#endif /* IR_SENDER_H */
#ifndef IR_SENDER_H
#define IR_SENDER_H

#define startBurstLengthInMs
#define burstPauseLengthInMs

#include <stdint.h>

// Initialize IR LED pin
void led_init();

// IR transmission functions
void led_start_burst();
void led_send_one();
void led_send_zero();
void led_run_burst();

// Check whether an LED operation is active
bool led_is_busy();

#endif
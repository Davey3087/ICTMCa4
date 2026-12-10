#ifndef IR_SENDER_H
#define IR_SENDER_H

#define startBurstLengthInMs
#define burstPauseLengthInMs

#include <stdint.h>

// Initialize IR LED pin
void led_init();

// IR transmission functions
void startBurst();
void sendOne();
void sendZero();

// Check whether an LED operation is active
bool getProtocolBusy();

#endif
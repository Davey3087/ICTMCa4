#define startBurstLengthInMs
#define burstPauseLengthInMs

void led_init();
void startBurst();
#ifndef LED_H
#define LED_H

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

void sendOne();
void sendZero();
bool getProtocolBusy();
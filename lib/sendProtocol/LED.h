#define startBurstLengthInMs
#define burstPauseLengthInMs

void LEDinit();
void startBurst();
#ifndef LED_H
#define LED_H

#include <stdint.h>

// Initialize IR LED pin
void LEDinit();

// IR transmission functions
void startBurst();
void sendOne();
void sendZero();
void sendStopBurst();

// Check whether an LED operation is active
bool getProtocolBusy();

#endif

void sendOne();
void sendZero();
bool getProtocolBusy();
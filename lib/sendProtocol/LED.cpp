#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer.h"

// bursts for the startburst. Pause is the time the LED is not sending
#define startBurstLengthInMs 2.4
#define burstPauseLengthInMs 0.6

// bursts for the stopburst
#define stopburstLengthInMs 0.8

// Low means the time the LED is off.
// ZeroLow and Burst are both 0.42ms, if this needs to change in the future they are already seperated
#define logicalBurstInMs 0.42
#define logicalZeroLowInMs 0.42
#define logicalOneLowInMs 1.26

#define TICK_LENGTH 13.1875

uint8_t startPulseTicks = (startBurstLengthInMs * 1000) / TICK_LENGTH;
uint8_t startPausePulseTicks = (burstPauseLengthInMs * 1000) / TICK_LENGTH;

uint8_t stopPulseTicks = (stopburstLengthInMs * 1000) / TICK_LENGTH;

uint8_t logicalTicks = (logicalBurstInMs * 1000) / TICK_LENGTH;
uint8_t logicalZeroTicks = (logicalZeroLowInMs * 1000) / TICK_LENGTH;
uint8_t logicalOneTicks = (logicalOneLowInMs * 1000) / TICK_LENGTH;

uint16_t startTicks = 0;

bool protocolBusy = false;

bool getProtocolBusy()
{
    return protocolBusy;
}

enum BurstState
{
    IDLE,
    BURST,
    PAUSE
};

BurstState burstState = IDLE;

void LEDinit()
{
    DDRD |= (1 << DDD6);       // Set D6 as output
    PORTD &= ~(1 << PORTD6);   // Set D6 LOW (LED OFF)
}

void startBurst()
{
    uint8_t old_sreg = SREG;
    cli();

    uint16_t ticks = getTickCounterProtocol();

    switch (burstState)
    {
    case IDLE:
        startTicks = ticks;
        burstState = BURST;
        protocolBusy = true;

        // LED ON
        //PORTD |= (1 << PORT6);
        ir_enable_carrier();
        break;

    case BURST:
        if ((uint16_t)(ticks - startTicks) >= startPulseTicks)
        {
            // LED OFF
            //PORTD &= ~(1 << PORTD6);
            ir_disable_carrier();

            startTicks = ticks;
            burstState = PAUSE;
        }
        break;

    case PAUSE:
        if ((uint16_t)(ticks - startTicks) >= startPausePulseTicks)
        {
            burstState = IDLE;
            protocolBusy = false;
        }
        break;
    }

    SREG = old_sreg;
}

void sendOne()
{
    uint8_t old_sreg = SREG;
    cli();

    uint16_t ticks = getTickCounterProtocol();

    switch (burstState)
    {
    case IDLE:
        startTicks = ticks;
        burstState = BURST;
        protocolBusy = true;

        //PORTD |= (1 << PORT6);
        ir_enable_carrier();
        break;

    case BURST:
        if ((uint16_t)(ticks - startTicks) >= logicalTicks)
        {
            //PORTD &= ~(1 << PORTD6);
            ir_disable_carrier();
            startTicks = ticks;
            burstState = PAUSE;
        }
        break;

    case PAUSE:
        if ((uint16_t)(ticks - startTicks) >= logicalOneTicks)
        {
            burstState = IDLE;
            protocolBusy = false;
        }
        break;
    }

    SREG = old_sreg;
}

void sendZero()
{
    uint8_t old_sreg = SREG;
    cli();

    uint16_t ticks = getTickCounterProtocol();

    switch (burstState)
    {
    case IDLE:
        startTicks = ticks;
        burstState = BURST;
        protocolBusy = true;

        //PORTD |= (1 << PORT6);
        ir_enable_carrier();
        break;

    case BURST:
        if ((uint16_t)(ticks - startTicks) >= logicalTicks)
        {
            //PORTD &= ~(1 << PORTD6);
            ir_disable_carrier();

            startTicks = ticks;
            burstState = PAUSE;
        }
        break;

    case PAUSE:
        if ((uint16_t)(ticks - startTicks) >= logicalZeroTicks)
        {
            burstState = IDLE;
            protocolBusy = false;
        }
        break;
    }

    SREG = old_sreg;
}

void sendStopBurst()
{
    uint8_t old_sreg = SREG;
    cli();

    uint16_t ticks = getTickCounterProtocol();

    switch (burstState)
    {
    case IDLE:
        startTicks = ticks;
        burstState = BURST;
        protocolBusy = true;
        ir_enable_carrier();
        break;

    case BURST:
        if ((uint16_t)(ticks - startTicks) >= stopPulseTicks)
        {
            ir_disable_carrier();
            burstState = IDLE;
            protocolBusy = false;
        }
        break;

    case PAUSE:
        break;
    }

    SREG = old_sreg;
}
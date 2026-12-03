#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer.h"

#define startBurstLengthInMs 2.4
#define burstPauseLengthInMs 0.6

#define TICK_LENGTH 13.1875

uint8_t pulseTicks = (startBurstLengthInMs * 1000) / TICK_LENGTH;
uint8_t pausePulseTicks = (burstPauseLengthInMs * 1000) / TICK_LENGTH;

enum BurstState
{
    IDLE,
    BURST,
    PAUSE
};

BurstState burstState = IDLE;

uint16_t startTicks = 0;

void LEDinit()
{
    DDRD |= (1 << DDD1);
    PORTD &= ~(1 << PORTD1);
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
        PORTD |= (1 << PORTD1);
        break;

    case BURST:
        if ((uint16_t)(ticks - startTicks) >= pulseTicks)
        {
            PORTD &= ~(1 << PORTD1);

            startTicks = ticks;
            burstState = PAUSE;
        }
        break;

    case PAUSE:
        if ((uint16_t)(ticks - startTicks) >= pausePulseTicks)
        {
            burstState = IDLE;
            PORTD &= ~(1 << PORTD1);
        }
        break;
    }

    SREG = old_sreg;
}
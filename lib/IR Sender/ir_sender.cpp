#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer.h"

// bursts for the startburst. Pause is the time the LED is not sending
#define startBurstLengthInMs 2.4
#define burstPauseLengthInMs 0.6

// Low means the time the LED is off.
// ZeroLow and Burst are both 0.42ms, if this needs to change in the future they are already seperated
#define logicalBurstInMs 0.42
#define logicalZeroLowInMs 0.42
#define logicalOneLowInMs 1.26

#define TICK_LENGTH 13.1875

uint8_t pulseTicks = (startBurstLengthInMs * 1000) / TICK_LENGTH;
uint8_t pausePulseTicks = (burstPauseLengthInMs * 1000) / TICK_LENGTH;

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

void led_init()
{
    DDRD |= (1 << DDD6);       // Set D6 as output
    PORTD &= ~(1 << PORTD6);   // Set D6 LOW (LED OFF)
}

void startBurst()
{
    uint8_t old_sreg = SREG;
    cli();

    uint16_t ticks = timer_get_protocol_ticks();

    switch (burstState)
    {
    case IDLE:
        startTicks = ticks;
        burstState = BURST;
        protocolBusy = true;

        // LED ON
        //PORTD |= (1 << PORT6);
        timer_enable_ir_carrier();
        break;

    case BURST:
        if ((uint16_t)(ticks - startTicks) >= pulseTicks)
        {
            // LED OFF
            //PORTD &= ~(1 << PORTD6);
            timer_disable_ir_carrier();

            startTicks = ticks;
            burstState = PAUSE;
        }
        break;

    case PAUSE:
        if ((uint16_t)(ticks - startTicks) >= pausePulseTicks)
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

    uint16_t ticks = timer_get_protocol_ticks();

    switch (burstState)
    {
    case IDLE:
        startTicks = ticks;
        burstState = BURST;
        protocolBusy = true;

        //PORTD |= (1 << PORT6);
        timer_enable_ir_carrier();
        break;

    case BURST:
        if ((uint16_t)(ticks - startTicks) >= logicalTicks)
        {
            //PORTD &= ~(1 << PORTD6);
            timer_disable_ir_carrier();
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

    uint16_t ticks = timer_get_protocol_ticks();

    switch (burstState)
    {
    case IDLE:
        startTicks = ticks;
        burstState = BURST;
        protocolBusy = true;

        //PORTD |= (1 << PORT6);
        timer_enable_ir_carrier();
        break;

    case BURST:
        if ((uint16_t)(ticks - startTicks) >= logicalTicks)
        {
            //PORTD &= ~(1 << PORTD6);
            timer_disable_ir_carrier();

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

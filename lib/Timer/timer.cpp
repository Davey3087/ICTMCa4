/** 
 * @file timer.cpp
 *
 * @brief Timer2 tick source (38 kHz IR carrier on D6)
 */

#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer.h"
#include "protocol_handler.h"

// Timer2 runs at 16 MHz without prescaler and restarts after
// TIMER2_COMPARE_VALUE + 1 = 211 counts
// One compare match (tick) takes 13.1875 us.
// Toggling every tick gives ~37.9 kHz carrier.
#define TIMER2_COMPARE_VALUE    (210U)

// 76 ticks = ~1.002 ms
#define IR_TICKS_PER_MS         (76U)

static volatile uint32_t millis_counter_u32 = 0U;
static volatile uint8_t ms_tick_counter_u8 = 0U;
static volatile uint16_t protocol_tick_counter_u16 = 0U;
static volatile bool b_carrier_enabled = false;

/*!
* @brief Timer2 compare match, runs once per tick (13.1875 us)
*/
ISR(TIMER2_COMPA_vect)
{
    if (b_carrier_enabled)
    {
        // Toggle LED pin
        PIND = (1 << PIND6);
    }

    ms_tick_counter_u8++;

    if (ms_tick_counter_u8 >= IR_TICKS_PER_MS)
    {
        ms_tick_counter_u8 = 0;
        millis_counter_u32++;
    }

    protocol_tick_counter_u16++;

    if ((protocol_tick_counter_u16 & 1U) == 0U)
    {
        protocol_send();
    }
}

/*!
* @brief Start Timer2 in CTC mode, with a compare match every 13.1875 us
*        and enable interupts
*/
void timer_init(void)
{
    // Set Timer2 to CTC mode with no prescaling
    TCCR2A = (1 << WGM21);
    TCCR2B = (1 << CS20);

    // Set compare value for 1ms interrupt
    OCR2A = TIMER2_COMPARE_VALUE;

    // Reset Timer2 counter
    TCNT2 = 0;

    // Enable Timer2 compare interrupt
    TIMSK2 = (1 << OCIE2A);

    // Enable global interrupts
    sei();
}

/*!
* @brief Milliseconds since timer_init()
*/
uint32_t timer_get_millis(void)
{
    uint32_t millis;
    uint8_t sreg = SREG;

    cli();
    millis = millis_counter_u32;
    SREG = sreg;

    return millis;
}

/*!
* @brief Start the 38 kHz carrier
*/
void timer_enable_ir_carrier(void)
{
    b_carrier_enabled = true;
}

/*!
* @brief Stop the 38 kHz carrier and switch LED off
*/
void timer_disable_ir_carrier(void)
{
    b_carrier_enabled = false;
    // Make sure LED is off between bursts
    PORTD &= ~(1 << PORTD6);
}

/*!
* @brief Ticks since timer_init(). Wraps at 65536
*/
uint16_t timer_get_protocol_ticks(void)
{
    return protocol_tick_counter_u16;
}
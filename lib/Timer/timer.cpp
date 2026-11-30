#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer.h"

static volatile uint32_t millis_counter_u32 = 0;

ISR(TIMER2_COMPA_vect)
{
    millis_counter_u32++;
}

void timer_init(void)
{
    // Set Timer2 to CTC mode with prescaler 64
    TCCR2A = (1 << WGM21);
    TCCR2B = (1 << CS22);

    // Set compare value for 1ms interrupt
    OCR2A = 249;

    // Reset Timer2 counter
    TCNT2 = 0; 

    // Enable Timer2 compare interrupt
    TIMSK2 = (1 << OCIE2A);

    // Enable global interrupts
    sei();
}

uint32_t timer_get_millis(void)
{
    uint32_t current_millis;
    uint8_t sreg = SREG;
    cli();
    current_millis = millis_counter_u32;
    SREG = sreg;
    return current_millis;
}
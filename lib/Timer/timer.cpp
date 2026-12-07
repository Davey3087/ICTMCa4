#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer.h"
#include "LED.h"

// ~1,002ms at 76 compare matches (38kHz carrier)
#define IR_TICKS_PER_MS 76U

static volatile uint32_t millis_counter_u32 = 0;
static volatile uint8_t ir_ticks_counter_u8 = 0;
static volatile uint16_t tickCounterProtocol = 0;
static volatile bool carrierEnabled = false;

ISR(TIMER2_COMPA_vect)
{
    // Carrier: toggle D6 every compare match -> ~37.9kHz square wave
    if (carrierEnabled)
    {
        PIND = (1 << PIND6);          // writing 1 to PINx toggles the pin (ATmega328P)
    }

    ir_ticks_counter_u8++;
    if (ir_ticks_counter_u8 >= IR_TICKS_PER_MS)
    {
        ir_ticks_counter_u8 = 0;
        millis_counter_u32++;
    }

    tickCounterProtocol++;
}

void timer_init(void)
{
    // Set Timer2 to CTC mode with no prescaling
    TCCR2A = (1 << WGM21);
    TCCR2B = (1 << CS20);

    // Set compare value for 1ms interrupt
    OCR2A = 210;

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

void ir_enable_carrier(void)
{
    carrierEnabled = true;
}

void ir_disable_carrier(void)
{
    carrierEnabled = false;
    PORTD &= ~(1 << PORTD6);          // make sure LED is off between bursts
}

uint16_t getTickCounterProtocol(){
    return tickCounterProtocol;
}
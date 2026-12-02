#include <avr/io.h>
#include <avr/interrupt.h>

uint8_t infrared_detected = 0;

void ir_receiver_init()
{
    // PD2 (D2) as input
    DDRD &= ~(1 << DDD2);

    // Enable pull-up
    PORTD |= (1 << PORTD2);

    // Configure INT0 to trigger on falling edge
    EICRA |= (1 << ISC01);
    EICRA &= ~(1 << ISC00);

    // Clear pending interrupt flag
    EIFR |= (1 << INTF0);

    // Enable INT0
    EIMSK |= (1 << INT0);

    sei();
}

// Triggered when the TSOP output goes LOW
ISR(INT0_vect)
{
    infrared_detected = 1;
}
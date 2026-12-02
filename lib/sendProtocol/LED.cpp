#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer.h"

uint32_t tempmillis = timer_get_millis();

void turnLEDon()
{
    DDRD |= (1 << DDD6);

    if (timer_get_millis() - tempmillis <= 1000)
    {
        PORTD |= (1 << PORTD6);
    }
    else
    {
        PORTD &= ~(1 << PORTD6);
        tempmillis = timer_get_millis();
    }

    
}
#include <avr/io.h>
#include "brightness.h"

#define min_brightness 30U
#define max_brightness 255U

void brightness_init(void)
{
    // Set PWM pin as output
    DDRD |= (1 << DDD5);

    TCCR0A |= (1 << COM0B1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS00);

    TIMSK0 = 0;

    // Set initial brightness
    OCR0B = max_brightness;

    ADMUX = (1 << REFS0) | (1 << ADLAR);

    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

void brightness_set(uint8_t brightness)
{
    OCR0B = brightness;
}

static uint8_t read_potentiometer(void)
{
    ADCSRA |= (1 << ADSC); // Start conversion
    while (ADCSRA & (1 << ADSC))
    {
        // Wait for conversion to complete
    };
    return ADCH;
}

void read_brightness_from_potentiometer(void)
{
    uint8_t pot_value = read_potentiometer();

    // Map potentiometer value to brightness range
    uint8_t brightness = (pot_value * (max_brightness - min_brightness)) / 255 + min_brightness;
    
    brightness_set(brightness);
}

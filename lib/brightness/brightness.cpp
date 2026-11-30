#include <avr/io.h>
#include "brightness.h"

#define min_brightness 30U
#define max_brightness 255U

void brightness_init(void)
{
    // Set PWM pin as output
    DDRD |= (1 << DDD5);

    // Set Timer0 to Fast PWM, non inverting, no prescaling
    TCCR0A |= (1 << COM0B1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS00);

    // Disable Timer0 interrupts
    TIMSK0 = 0;

    TCCR0A |= (1 << COM0B1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS00);

    // Set initial brightness
    OCR0B = max_brightness;

    // Set ADC to AVcc and left adjust
    ADMUX = (1 << REFS0) | (1 << ADLAR);

    // Enable ADC and set prescaler to 128
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

void brightness_set(uint8_t brightness)
{
    OCR0B = brightness;
}

static uint8_t read_potentiometer(void)
{
    // Select ADC channel
    ADCSRA |= (1 << ADSC);

    // Wait for conversion to complete
    while (ADCSRA & (1 << ADSC))
    {
    };
    return ADCH;
}

void read_brightness_from_potentiometer(void)
{
    // Read potentiometer value
    uint8_t pot_value = read_potentiometer();

    // Map potentiometer value to brightness range
    uint8_t brightness = (pot_value * (max_brightness - min_brightness)) / max_brightness + min_brightness;

    brightness_set(brightness);
}

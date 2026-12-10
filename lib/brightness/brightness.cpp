#include <avr/io.h>
#include "brightness.h"

#define MIN_BRIGHTNESS      (30U)
#define MAX_BRIGHTNESS      (255U)

/*!
 * @brief Start PWM on D5 at full brightness and set the ADC
 */
void brightness_init(void)
{
    // Set PWM pin as output
    DDRD |= (1 << DDD5);

    // Set Timer0 to Fast PWM, non inverting, no prescaling
    TCCR0A |= (1 << COM0B1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS00);

    // Disable Timer0 interrupts
    TIMSK0 = 0;

    // Set initial brightness
    OCR0B = MAX_BRIGHTNESS;

    // Set ADC to AVcc and left adjust
    ADMUX = (1 << REFS0) | (1 << ADLAR);

    // Enable ADC and set prescaler to 128
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

/*!
 * @brief Set the PWM duty cycle (0 = off, 255 = full brightness)
 */
void brightness_set(uint8_t brightness_u8)
{
    OCR0B = brightness_u8;
}

/*!
 * @brief Run one ADC conversion
 */
static uint8_t brightness_read_potentiometer(void)
{
    // Select ADC channel
    ADCSRA |= (1 << ADSC);

    // Wait for conversion to complete
    while (ADCSRA & (1 << ADSC))
    {
    };
    return ADCH;
}

/*!
 * @brief Read the potentiometer and set the brightness, mapped onto the
 *        range MIN_BRIGHTNESS to MAX_BRIGHTNESS
 */
void brightness_update(void)
{
    // Read potentiometer value
    const uint16_t pot_value_u16 = brightness_read_potentiometer();

    // Map potentiometer value to brightness range
    const uint16_t brightness_u16 = (pot_value_u16 * (MAX_BRIGHTNESS - MIN_BRIGHTNESS)) / 
                                    (MAX_BRIGHTNESS + MIN_BRIGHTNESS);

    brightness_set(brightness_u16);
}

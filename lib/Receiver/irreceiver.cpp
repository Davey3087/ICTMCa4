#include <avr/io.h>
#include <avr/interrupt.h>
#include "irreceiver.h"

// Timer1, prescaler 8 at 16 MHz, 1 tick = 0.5 us
#define us_to_ticks(us) ((uint16_t)((us) * 2U))

// Falling edge, burst to burst timing
// Start burst boundaries +- 400 us (2.6 ms to 3.4 ms)
#define start_burst_min us_to_ticks(2600U)
#define start_burst_max us_to_ticks(3400U)

// Data bit boundaries +- 300 us (0.6 ms to 2.1 ms)
#define bit_min us_to_ticks(600U)
#define bit_threshold us_to_ticks(1260U)
#define bit_max us_to_ticks(2100U)

// For multiple frames
// For futher expansion, the queue size must be a power of 2!
#define queue_size 4U

// Queue of received frames
static volatile uint32_t queue[queue_size];
static volatile uint8_t queue_head = 0;
static volatile uint8_t queue_tail = 0;

// Only used inside the ISR
static uint16_t last_edge = 0;
static uint32_t shift_register = 0;
static uint8_t bit_count = 0;
static bool receiving = false;


// Triggeres on falling edge of IR receiver
ISR(INT0_vect)
{
    uint16_t now = TCNT1;
    uint16_t interval = now - last_edge;
    last_edge = now;

    // Start burst
    if (interval >= start_burst_min && interval <= start_burst_max)
    {
        receiving = true;
        shift_register = 0;
        bit_count = 0;
        return;
    }

    // Ignore edges if not receiving a frame
    if (!receiving)
    {
        return;
    }

    // Data bit
    if (interval < bit_min || interval > bit_max)
    {
        receiving = false;
        return;
    }

    // Shift in the new bit
    shift_register <<= 1;

    // If interval is greater than threshold, its a 1, otherwise its a 0
    if (interval > bit_threshold)
    {
        shift_register |= 1UL;
    }
    bit_count++;

    // The edge that completes the last bit is the stop burst
    if (bit_count == IR_FRAME_BITS)
    {
        uint8_t next = (queue_head + 1U) & (queue_size - 1U);

        // If queue is full drop the frame, otherwise add it to the quee
        if (next != queue_tail)
        {
            queue[queue_head] = shift_register;
            queue_head = next;
        }
        receiving = false;
    }
}


void ir_receiver_init(void)
{
    // Save SREG
    uint8_t sreg = SREG;

    // Disable interrupts
    cli();

    // PD2 input with pull-up
    DDRD &= ~(1 << DDD2);
    PORTD |= (1 << PORTD2);

    // Timer1 normal mode prescaler 8
    TCCR1A = 0;
    TCCR1B = (1 << CS11);
    TIMSK1 = 0;

    // INT0 on falling edge
    EICRA = (EICRA & ~((1 << ISC01) | (1 << ISC00))) | (1 << ISC01);
    EIFR = (1 << INTF0);
    EIMSK |= (1 << INT0);

    SREG = sreg;
    sei();
}

bool ir_receiver_read(uint32_t *frame)
{
    bool available = false;
    uint8_t sreg = SREG;

    // Disable interrupts
    cli();

    // If the queue is not empty, return the next frame
    if (queue_tail != queue_head)
    {
        *frame = queue[queue_tail];
        queue_tail = (queue_tail + 1U) & (queue_size - 1U);
        available = true;
    }

    SREG = sreg;
    return available;
}
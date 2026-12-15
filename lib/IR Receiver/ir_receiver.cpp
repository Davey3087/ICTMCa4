/** 
 * @file ir_receiver.cpp
 *
 * @brief Decodes IR frames from the receiver on PD2.
 *        Timer1 measures the time in between falling edges.
 *        Complete frames are put in a small queue.
 */

#include <avr/io.h>
#include <avr/interrupt.h>
#include "ir_receiver.h"

// Timer1, prescaler 8 at 16 MHz, 1 tick = 0.5 us
#define TICKS_PER_US                (2U)

// Falling edge, burst to burst timing
// Start burst boundaries +- 400 us (2.6 ms to 3.4 ms)
#define START_BURST_MIN             (2600U * TICKS_PER_US)
#define START_BURST_MAX             (3400U * TICKS_PER_US)

// Data bit boundaries +- 300 us (0.6 ms to 2.1 ms)
#define BIT_MIN                     (600U * TICKS_PER_US)
#define BIT_THRESHOLD               (1260U * TICKS_PER_US)
#define BIT_MAX                     (2100U * TICKS_PER_US)

// Sequence number bit position in payload
#define IR_SEQ_SHIFT                (8U)
#define IR_SEQ_MASK                 (0x03UL)

// For multiple frames
// For futher expansion, the queue size must be a power of 2!
#define QUEUE_SIZE                  (4U)

// Queue of received frames
static volatile uint32_t    queue_u32[QUEUE_SIZE];
static volatile uint8_t     queue_head_u8 = 0U;
static volatile uint8_t     queue_tail_u8 = 0U;

// Only used inside the ISR
static uint16_t last_edge_u16 = 0U;
static uint32_t shift_register_u32 = 0U;
static uint8_t  bit_count_u8 = 0U;
static bool     b_receiving = false;

// Last accepted sequence number 
static uint8_t  last_seq_u8 = 0U;
static bool     b_seq_valid = false;

/*!
 * @brief INT0. Runs every falling edge of IR receiver output
 */
ISR(INT0_vect)
{
    const uint16_t now_u16 = TCNT1;

    // Timer1 wraps at 66536
    const uint16_t interval_u16 = (uint16_t)(now_u16 - last_edge_u16);

    last_edge_u16 = now_u16;

    if ((interval_u16 >= START_BURST_MIN) && (interval_u16 <= START_BURST_MAX))
    {
        // Start burst
        b_receiving = true;
        shift_register_u32 = 0U;
        bit_count_u8 = 0U;
    }
    else if (!b_receiving)
    {
        // Ignore edges if not receiving a frame
    }
    else if (interval_u16 < BIT_MIN || interval_u16 > BIT_MAX)
    {
        // Invalid bit timing
        b_receiving = false;
    }
    else
    {
        // Shift in the new bit
        shift_register_u32 <<= 1;

        // If interval is greater than threshold, its a 1, otherwise its a 0
        if (interval_u16 > BIT_THRESHOLD)
        {
            shift_register_u32 |= 1UL;
        }
        bit_count_u8++;

        // The edge that completes the last bit is the stop burst
        if (bit_count_u8 == IR_FRAME_BITS)
        {
            const uint8_t next_u8 = (queue_head_u8 + 1U) & (QUEUE_SIZE - 1U);

            // If queue is full drop the frame, otherwise add it to the quee
            if (next_u8 != queue_tail_u8)
            {
                queue_u32[queue_head_u8] = shift_register_u32;
                queue_head_u8 = next_u8;
            }
            b_receiving = false;
        }
    }
}

/*!
 * @brief Configure PD2/INT0 and Timer1
 */
void ir_receiver_init(void)
{
    // Save SREG
    uint8_t sreg_u8 = SREG;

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

    SREG = sreg_u8;
    sei();
}


/*!
 * @brief Take the oldest frame from the queue
 */
bool ir_receiver_read(uint32_t *p_frame)
{
    bool b_available = false;
    uint8_t sreg_u8 = SREG;

    // Disable interrupts
    cli();

    // If the queue is not empty, return the next frame
    if (queue_tail_u8 != queue_head_u8)
    {
        *p_frame = queue_u32[queue_tail_u8];
        queue_tail_u8 = (queue_tail_u8 + 1U) & (QUEUE_SIZE - 1U);
        b_available = true;
    }

    SREG = sreg_u8;
    return b_available;
}

/*!
 * @brief Take the oldest frame from the queue that is not a repeat.
 *        Frame with the same sequence number are discarded
 */
bool ir_receiver_get_new(uint32_t *p_frame)
{
    uint32_t frame_u32;

    while (ir_receiver_read(&frame_u32))
    {
        const uint8_t sequence_u8 = (uint8_t)((frame_u32 >> IR_SEQ_SHIFT) & IR_SEQ_MASK);

        if (b_seq_valid && (sequence_u8 == last_seq_u8))
        {
            // Repeated frame, skip
            continue;
        }

        last_seq_u8 = sequence_u8;
        b_seq_valid = true;
        *p_frame = frame_u32;
        return true;
    }

    return false;
}

/*!
 * @brief Empty whole queue and forget last sequence number
 */
void ir_receiver_flush(void)
{
    uint8_t sreg_u8 = SREG;

    cli();
    queue_tail_u8 = queue_head_u8;
    SREG = sreg_u8;

    b_seq_valid = false;
}
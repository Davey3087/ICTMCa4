/** @file ir_sender.cpp
 *
 * @brief Logic for startburst, bits and endbit,
 *        keeps sending until led_is_busy() returns false
 */

#include <avr/io.h>
#include <avr/interrupt.h>
#include "ir_sender.h"
#include "timer.h"

// Pulse timing in microseconds.
#define START_BURST_US          (2400UL)
#define START_PAUSE_US          (600UL)
#define DATA_BURST_US           (420UL)
#define ZERO_LOW_US             (420UL)
#define ONE_LOW_US              (1260UL)
#define STOP_BURST_US           (800UL)
#define STOP_PAUSE_US           (0UL)

// One timer tick is 211 CPU cycles at 16 cycles per us (13.1875 us)
// must match TIMER2_COMPARE_VALUE in timer.cpp
#define CPU_CYCLES_PER_US       (16UL)
#define CPU_CYCLES_PER_TICK     (211UL)

#define START_BURST_TICKS \
    ((START_BURST_US * CPU_CYCLES_PER_US) / CPU_CYCLES_PER_TICK)
#define START_PAUSE_TICKS \
    ((START_PAUSE_US * CPU_CYCLES_PER_US) / CPU_CYCLES_PER_TICK)
#define DATA_BURST_TICKS \
    ((DATA_BURST_US * CPU_CYCLES_PER_US) / CPU_CYCLES_PER_TICK)
#define ZERO_LOW_TICKS \
    ((ZERO_LOW_US * CPU_CYCLES_PER_US) / CPU_CYCLES_PER_TICK)
#define ONE_LOW_TICKS \
    ((ONE_LOW_US * CPU_CYCLES_PER_US) / CPU_CYCLES_PER_TICK)
#define STOP_BURST_TICKS \
    ((STOP_BURST_US * CPU_CYCLES_PER_US) / CPU_CYCLES_PER_TICK)
//Stopticks for pause is 0, because the stopburst doesnt need to be clearly defined
#define STOP_PAUSE_TICKS \
    ((STOP_PAUSE_US * CPU_CYCLES_PER_US) / CPU_CYCLES_PER_TICK)
    
typedef enum
{
    BURST_STATE_IDLE,
    BURST_STATE_BURST,
    BURST_STATE_PAUSE
} burst_state_t;

static void led_run_burst(uint16_t burst_ticks_u16, uint16_t pause_ticks);

static burst_state_t burst_state = BURST_STATE_IDLE;
static uint16_t start_ticks_u16 = 0U;
static bool b_busy = false;

/*!
 * @brief Configure D6 as output with LED off
 */
void led_init(void)
{
    DDRD |= (1U << DDD6);
    PORTD &= ~(1U << PORTD6);
}

/*!
 * @brief True while a burst or pause is in progress
 */
bool led_is_busy(void)
{
    return b_busy;
}

/*!
 * @brief Send the start burst
 */
void led_start_burst(void)
{
    led_run_burst(START_BURST_TICKS, START_PAUSE_TICKS);
}

/*!
 * @brief Send a logical one
 */
void led_send_one(void)
{
    led_run_burst(DATA_BURST_TICKS, ONE_LOW_TICKS);
}

/*!
 * @brief Send a logical zero
 */
void led_send_zero(void)
{
    led_run_burst(DATA_BURST_TICKS, ZERO_LOW_TICKS);
}

/*!
 * @brief Send the stop burst
 */
void led_stop_burst(void)
{
    led_run_burst(STOP_BURST_TICKS, STOP_PAUSE_TICKS);
}

/*!
 * @brief Advance the burst state machine by one step
 */
static void led_run_burst(uint16_t burst_ticks_u16, uint16_t pause_ticks_u16)
{
    uint8_t  sreg_u8 = SREG;
    uint16_t now_u16;
    uint16_t elapsed_u16;

    cli();

    now_u16 = timer_get_protocol_ticks();

    // The tick counter wraps at 65536
    elapsed_u16 = (uint16_t)(now_u16 - start_ticks_u16);

    switch (burst_state)
    {
        case BURST_STATE_IDLE:
        {
            start_ticks_u16 = now_u16;
            burst_state = BURST_STATE_BURST;
            b_busy = true;
            timer_enable_ir_carrier();
        }
        break;

        case BURST_STATE_BURST:
        {
            if (elapsed_u16 >= burst_ticks_u16)
            {
                timer_disable_ir_carrier();
                start_ticks_u16 = now_u16;
                burst_state = BURST_STATE_PAUSE;
            }
        }
        break;

        case BURST_STATE_PAUSE:
        {
            if (elapsed_u16 >= pause_ticks_u16)
            {
                burst_state = BURST_STATE_IDLE;
                b_busy = false;
            }
        }
        break;

        default:
        {
            timer_disable_ir_carrier();
            burst_state = BURST_STATE_IDLE;
            b_busy = false;
        }
        break;
    }

    SREG = sreg_u8;
}

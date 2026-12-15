
/** @file protocol.cpp
 *
 * @brief Sends one IR frame without blocking
 */

#include <stdint.h>
#include "ir_sender.h"
#include "protocol_handler.h"
#include "ir_send_queue.h"

#define FRAME_LAST_BIT              (17U)

/*!
 * @brief Returns the value of the specified bit in a frame
 */
static uint8_t get_bit(uint32_t frame, uint8_t bit_number)
{
    return (frame >> bit_number) & 1U;
}

typedef enum
{
    PROTOCOL_STATE_IDLE,
    PROTOCOL_STATE_START_BURST,
    PROTOCOL_STATE_WAIT_START_BURST,
    PROTOCOL_STATE_SEND_BIT,
    PROTOCOL_STATE_WAIT_BIT,
    PROTOCOL_STATE_STOP_BURST,
    PROTOCOL_STATE_WAIT_STOP_BURST,
    PROTOCOL_STATE_DONE
} protocol_state_t;

static volatile protocol_state_t protocol_state = PROTOCOL_STATE_IDLE;

static uint8_t current_bit_value_u8 = 0U;
static uint8_t current_bit_number_u8 = 0U;
static uint32_t current_frame_u32 = 0U;

/*!
 * @brief Start sending a frame, unless a frame is already being sent
 */
void protocol_start(void)
{
    if (protocol_state != PROTOCOL_STATE_IDLE &&
        protocol_state != PROTOCOL_STATE_DONE)
    {
        return;
    }

    if (led_is_busy())
        return;

    if (!send_queue_pop(&current_frame_u32))
        return;

    current_bit_number_u8 = FRAME_LAST_BIT;

    protocol_state = PROTOCOL_STATE_START_BURST;
}

/*!
 * @brief Advance the frame transmission by one step
 */
void protocol_send(void)
{
    switch (protocol_state)
    {
        case PROTOCOL_STATE_IDLE:
            break;


        case PROTOCOL_STATE_START_BURST:

            led_start_burst();

            protocol_state = PROTOCOL_STATE_WAIT_START_BURST;

            break;


        case PROTOCOL_STATE_WAIT_START_BURST:

            // Continue updating the start burst
            led_start_burst();

            if (!led_is_busy())
            {
                protocol_state = PROTOCOL_STATE_SEND_BIT;
            }

            break;


        case PROTOCOL_STATE_SEND_BIT:

            current_bit_value_u8 = get_bit(current_frame_u32, current_bit_number_u8);

            if (current_bit_value_u8 == 1)
            {
                led_send_one();
            }
            else
            {
                led_send_zero();
            }

            protocol_state = PROTOCOL_STATE_WAIT_BIT;

            break;


        case PROTOCOL_STATE_WAIT_BIT:

            // Continue updating the current bit
            if (current_bit_value_u8 == 1)
            {
                led_send_one();
            }
            else
            {
                led_send_zero();
            }

            if (!led_is_busy())
            {
                if (current_bit_number_u8 == 0)
                {
                    protocol_state = PROTOCOL_STATE_STOP_BURST;
                }
                else
                {
                    current_bit_number_u8--;

                    protocol_state = PROTOCOL_STATE_SEND_BIT;
                }
            }

            break;


        case PROTOCOL_STATE_STOP_BURST:

            led_stop_burst();

            protocol_state = PROTOCOL_STATE_WAIT_STOP_BURST;

            break;

        case PROTOCOL_STATE_WAIT_STOP_BURST:
        
            // Continue updating the stop burst
            led_stop_burst();

            if (!led_is_busy())
            {
                protocol_state = PROTOCOL_STATE_DONE;
            }

            break;

        case PROTOCOL_STATE_DONE:
            break;
    }
}

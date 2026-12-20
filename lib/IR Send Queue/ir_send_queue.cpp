#include "ir_send_queue.h"
#include <stdint.h>
#include <stdbool.h>

// For multiple frames
// For futher expansion, the queue size must be a power of 2!
#define SEND_QUEUE_SIZE                  (4U)

#define SEND_QUEUE_START_POSITION        (0U)

#define SEND_QUEUE_NEXT_POSITION         (1U)

// Queue for sending frames
static volatile uint32_t    send_queue_u32[SEND_QUEUE_SIZE];
static volatile uint8_t     send_queue_head_u8 = 0U;
static volatile uint8_t     send_queue_tail_u8 = 0U;

/*!
 * @brief Returns true if send queue is empty and false if send queue is not empty
 */
bool is_send_queue_empty()
{
    if (send_queue_head_u8 == send_queue_tail_u8)
    {
        return true;
    }
    
    return false;
}

/*!
* @brief push new frame onto send queue
*/
bool send_queue_push(uint32_t frame)
{
    uint8_t next_head = send_queue_head_u8 + SEND_QUEUE_NEXT_POSITION;

    if (next_head == SEND_QUEUE_SIZE)
    {
        next_head = SEND_QUEUE_START_POSITION;
    }

    if (next_head != send_queue_tail_u8)
    {
        send_queue_u32[send_queue_head_u8] = frame;
        send_queue_head_u8++;

        if (send_queue_head_u8 == SEND_QUEUE_SIZE)
        {
            send_queue_head_u8 = SEND_QUEUE_START_POSITION;
        }

        return true;
    }

    return false;

}

/*!
 * @brief Pop the oldest frame from the send queue.
 */
bool send_queue_pop(uint32_t *p_frame)
{
    if (!is_send_queue_empty())
    {
        *p_frame = send_queue_u32[send_queue_tail_u8];
        send_queue_tail_u8++;

        if (send_queue_tail_u8 == SEND_QUEUE_SIZE)
        {
            send_queue_tail_u8 = SEND_QUEUE_START_POSITION;
        }

        return true;
    }

    return false;

}
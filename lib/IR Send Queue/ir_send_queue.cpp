#include "ir_send_queue.h"
#include <stdint.h>
#include <stdbool.h>

// For multiple frames
// For futher expansion, the queue size must be a power of 2!
#define SEND_QUEUE_SIZE                  (4U)

// Queue for sending frames
static volatile uint32_t    send_queue_u32[SEND_QUEUE_SIZE];
static volatile uint8_t     send_queue_head_u8 = 0U;
static volatile uint8_t     send_queue_tail_u8 = 0U;

/*!
 * @brief Returns true if send queue is empty and false if send queue is not empty
 */
static bool is_send_queue_empty()
{
    if (send_queue_head_u8 == send_queue_tail_u8)
    {
        return true;
    }
    
    return false;
}
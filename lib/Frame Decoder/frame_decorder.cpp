/**
 * @file frame_decoder.cpp
 *
 * @brief Splits a frame into seperate variables, MSB-first
 */

#include <stddef.h>
#include "frame_decorder.h"
#include "ir_receiver.h"


// Bit positions per field
#define FRAME_CRC_SHIFT         (0U)
#define FRAME_CRC_MASK          (0xFFUL)

#define FRAME_SEQ_SHIFT         (8U)
#define FRAME_SEQ_MASK          (0x03UL)

#define FRAME_DATA_SHIFT        (10U)
#define FRAME_DATA_MASK         (0x0FUL)

#define FRAME_COMMAND_SHIFT     (14U)
#define FRAME_COMMAND_MASK      (0x07UL)

#define FRAME_SENDER_SHIFT      (17U)
#define FRAME_SENDER_MASK       (0x01UL)

// Last stored frame
static ir_frame_t last_frame = {0U, 0U, 0U, 0U, 0U};

// Check for correct payload length
static_assert(IR_FRAME_BITS == 18U, "incorrect frame format, expected an 18 bit frame"); 

/*!
 * @brief Split a raw frame from receiver queue into seperate values
 */
void frame_decode(uint32_t raw_frame_u32, ir_frame_t *p_frame)
{
    if (p_frame != NULL)
    {
        p_frame->sender_u8  = (uint8_t)((raw_frame_u32 >> FRAME_SENDER_SHIFT)   & FRAME_SENDER_MASK);
        p_frame->command_u8 = (uint8_t)((raw_frame_u32 >> FRAME_COMMAND_SHIFT)  & FRAME_COMMAND_MASK);
        p_frame->data_u8    = (uint8_t)((raw_frame_u32 >> FRAME_DATA_SHIFT)     & FRAME_DATA_MASK);
        p_frame->seq_u8     = (uint8_t)((raw_frame_u32 >> FRAME_SEQ_SHIFT)      & FRAME_SEQ_MASK);
        p_frame->crc_u8     = (uint8_t)((raw_frame_u32 >> FRAME_CRC_SHIFT)      & FRAME_CRC_MASK);
    }
}


/*!
 * @brief Decode a raw frame and store it
 */
void frame_update(uint32_t raw_frame_u32)
{
    frame_decode(raw_frame_u32, &last_frame);
}

/*!
 * @brief Sender ID of the last stored frame
 */
uint8_t frame_get_sender(void)
{
    return last_frame.sender_u8;
}

/*!
 * @brief Command of the last stored frame
 */
uint8_t frame_get_command(void)
{
    return last_frame.command_u8;
}

/*!
 * @brief Data of the last stored frame
 */
uint8_t frame_get_data(void)
{
    return last_frame.data_u8;
}

/*!
 * @brief Sequence number of the last stored frame
 */
uint8_t frame_get_seq(void)
{
    return last_frame.seq_u8;
}

/*!
 * @brief CRC-8 of the last stored frame
 */
uint8_t frame_get_crc(void)
{
    return last_frame.crc_u8;
}
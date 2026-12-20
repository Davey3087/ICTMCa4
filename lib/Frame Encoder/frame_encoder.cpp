#include "frame_encoder.h"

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

#define CRC8_POLY               (0x07U)

#define SEQ_NUMBER_MAX          (3U)
#define SEQ_NUMBER_MIN          (0U)

#define COMMAND_OBJECT_LANE_MAX (4U)
#define COMMAND_PLAYER_POSITION (5U)
#define COMMAND_POWER_UP        (6U)
#define COMMAND_GAME_STATUS     (7U)
#define SENDER_ID               (0U)

/*!
 * @brief calculate crc8 based on encode_frame
 */
uint8_t calculate_crc8(uint16_t bits)
{
    uint8_t crc_u8 = 0;

    for (int i = 9; i >= 0; i--)
    {
        uint8_t bit_i_u8 = (bits >> i) & 1U;
        uint8_t top_u8 = (crc_u8 >> 7) & 1U;

        crc_u8 <<= 1;

        if ((bit_i_u8 ^ top_u8) == 1U)
        {
            crc_u8 ^= CRC8_POLY;
        }
        
    }

    return crc_u8;
}

/*!
 * @brief Build 18 bit frame
 */
uint32_t encode_frame(uint8_t sender, uint8_t command, uint8_t data, uint8_t seq)
{
    uint32_t frame_u32 = 0;

    frame_u32 |= (static_cast<uint32_t>(sender) & FRAME_SENDER_MASK) << FRAME_SENDER_SHIFT;
    frame_u32 |= (static_cast<uint32_t>(command) & FRAME_COMMAND_MASK) << FRAME_COMMAND_SHIFT;
    frame_u32 |= (static_cast<uint32_t>(data) & FRAME_DATA_MASK) << FRAME_DATA_SHIFT;
    frame_u32 |= (static_cast<uint32_t>(seq) & FRAME_SEQ_MASK) << FRAME_SEQ_SHIFT;

    uint16_t bits_u16 = frame_u32 >> FRAME_SEQ_SHIFT;
    uint8_t crc_u8 = calculate_crc8(bits_u16);
    frame_u32 |= (static_cast<uint32_t>(crc_u8) & FRAME_CRC_MASK) << FRAME_CRC_SHIFT;

    return frame_u32;

}

/*!
 * @brief Returns current sequence number and ups it by one for next call
 */
static uint8_t next_seq_number()
{
    static uint8_t seq_number_u8 = SEQ_NUMBER_MIN;

    uint8_t current_seq_number_u8 = seq_number_u8;

    seq_number_u8++;

    if (seq_number_u8 > SEQ_NUMBER_MAX)
    {
        seq_number_u8 = SEQ_NUMBER_MIN;
    }

    return current_seq_number_u8;

}
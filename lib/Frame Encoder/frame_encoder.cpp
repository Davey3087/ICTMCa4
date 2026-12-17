#include "frame_decoder.h"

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

uint32_t encode_frame(uint8_t sender, uint8_t command, uint8_t data, uint8_t seq)
{
    uint32_t frame = 0;

    frame |= (static_cast<uint32_t>(sender) & FRAME_SENDER_MASK) << FRAME_SENDER_SHIFT;
    frame |= (static_cast<uint32_t>(command) & FRAME_COMMAND_MASK) << FRAME_COMMAND_SHIFT;
    frame |= (static_cast<uint32_t>(data) & FRAME_DATA_MASK) << FRAME_DATA_SHIFT;
    frame |= (static_cast<uint32_t>(seq) & FRAME_SEQ_MASK) << FRAME_SEQ_SHIFT;

    return frame;

}
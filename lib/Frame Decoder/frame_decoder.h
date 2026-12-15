/**
 * @file frame_decoder.h
 *
 * @brief Splits a frame into seperate variables, MSB-first
 */
 
#ifndef FRAME_DECODER_H
#define FRAME_DECODER_H
 
#include <stdint.h>
 
// Decoded payload of one frame
typedef struct
{
    uint8_t sender_u8;
    uint8_t command_u8;
    uint8_t data_u8;
    uint8_t seq_u8;
    uint8_t crc_u8;
} ir_frame_t;
 
void frame_decode(uint32_t raw_frame_u32, ir_frame_t *p_frame);
void    frame_update(uint32_t raw_frame_u32);

// Getters for last stored frame
uint8_t frame_get_sender(void);
uint8_t frame_get_command(void);
uint8_t frame_get_data(void);
uint8_t frame_get_seq(void);
uint8_t frame_get_crc(void);
 
#endif /* FRAME_DECODER_H */
#ifndef FRAME_ENCODER_H
#define FRAME_ENCODER_H

#include <stdint.h>

uint32_t encode_frame(uint8_t sender, uint8_t command, uint8_t data, uint8_t seq);
uint8_t calculate_crc8(uint16_t bits);
static uint8_t next_seq_number();

#endif
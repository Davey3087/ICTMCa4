#ifndef IRRECEIVER_H
#define IRRECEIVER_H

#include <stdint.h>
#include <stdbool.h>

#define IR_FRAME_BITS 18U

void ir_receiver_init(void);
bool ir_receiver_read(uint32_t *frame);

#endif
#ifndef IR_RECEIVER_H
#define IR_RECEIVER_H

#include <stdint.h>
#include <stdbool.h>

#define IR_FRAME_BITS   (18U)

void ir_receiver_init(void);
bool ir_receiver_read(uint32_t *p_frame);
bool ir_receiver_get_new(uint32_t *p_frame);
void ir_receiver_flush(void);

#endif /* IR_RECEIVER_H */
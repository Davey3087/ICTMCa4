#ifndef IR_SEND_QUEUE_H
#define IR_SEND_QUEUE_H

#include <stdbool.h>
#include <stdint.h>

bool is_send_queue_empty(void);
bool send_queue_push(uint32_t frame);
bool send_queue_pop(uint32_t *p_frame);

#endif

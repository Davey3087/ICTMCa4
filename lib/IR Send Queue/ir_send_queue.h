#ifndef IR_SEND_QUEUE_H
#define IR_SEND_QUEUE_H

#include <stdbool.h>

bool is_send_queue_empty(void);
void send_queue_push(uint32_t frame);

#endif

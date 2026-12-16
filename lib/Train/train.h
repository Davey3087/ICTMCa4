#ifndef TRAIN_H
#define TRAIN_H

#include <stdint.h>
#include <stdbool.h>

typedef enum
{
    TRAIN_SINGLE = 1,
    TRAIN_DOUBLE = 2,
    TRAIN_TRIPLE = 3
} train_type_t;

void train_init(void);
void train_update(void);
bool train_spawn(uint8_t lane_u8, train_type_t type);
uint16_t train_total_height(train_type_t type);

// Check nunchuk input for train spawn commands
// Will be removed once train spawning through IR is implemented
void train_check_nunchuk_input(void);

bool train_check_collision(uint8_t lane_u8);

void train_draw_all(void);

#endif /* TRAIN_H */
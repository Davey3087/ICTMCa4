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

void train_draw(uint8_t train_index);
void train_remove(const train_type_t *train, int16_t pos_y);
void train_init(void);
void train_update(void);
uint16_t train_total_height(train_type_t type);
bool train_spawn(uint8_t lane, train_type_t type);

// Check nunchuk input for train spawn commands
// Will be removed once train spawning through IR is implemented
void train_check_nunchuk_input(void);

bool train_check_collision(uint8_t lane);

#endif
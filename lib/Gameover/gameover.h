#ifndef GAMEOVER_H
#define GAMEOVER_H

#include <stdint.h>

void gameover_show(void);

// Temporary function to check for serial input to trigger game over
// Will be removed once collision detection is implemented
// Type "gameover" in the serial monitor to trigger game over
bool gameover_check_serial_input(void);

#endif
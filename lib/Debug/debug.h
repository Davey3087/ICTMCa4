/** @file debug.h
 *
 * @brief Functions for debugging the game
 */

#ifndef DEBUG_H
#define DEBUG_H

#include <stdint.h>

// 1 = debugging mode on, 0 = off
#define DEBUGGING_MODE      1

#if DEBUGGING_MODE
void debug_init(void);
void debug_update(uint32_t frame_start_u32);
#endif

#endif /* DEBUG_H */
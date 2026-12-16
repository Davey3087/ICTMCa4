/** @file debug.cpp
 *
 * @brief Functions for debugging the game
 */

#include "debug.h"

#if DEBUGGING_MODE

#include <stdlib.h>
#include "display.h"
#include "timer.h"

#define DEBUG_WINDOW_MS     (1000U)
#define DEBUG_TEXT_X        (250U)
#define DEBUG_FPS_Y         (5U)
#define DEBUG_MAX_FRAME_Y   (25U)
#define DEBUG_TEXT_SIZE     (2U)
#define DEBUG_AREA_WIDTH    (60U)
#define DEBUG_AREA_HEIGHT   (40U)

static uint32_t window_start_u32 = 0U;
static uint8_t frame_count_u8 = 0U;
static uint16_t max_frame_ms_u16 = 0U;

/*!
 * @brief Start a new debuggin window
 */
void debug_init(void)
{
    window_start_u32 = timer_get_millis();
    frame_count_u8 = 0U;
    max_frame_ms_u16 = 0U;
}

/*!
 * @brief Call every frame to update the debugging information
 */
void debug_update(uint32_t frame_start_u32)
{
    const uint32_t now_u32 = timer_get_millis();
    const uint16_t frame_ms_u16 = (uint16_t)(now_u32 - frame_start_u32);

    frame_count_u8++;

    // Update max frame time if current frame is longer
    if (frame_ms_u16 > max_frame_ms_u16)
    {
        max_frame_ms_u16 = frame_ms_u16;
    }

    // If the debugging window has passed, update the display and reset counters
    if ((now_u32 - window_start_u32) >= DEBUG_WINDOW_MS)
    {
        char text[6];

        display_erase_rect(DEBUG_TEXT_X, DEBUG_FPS_Y, 
                           DEBUG_AREA_WIDTH, DEBUG_AREA_HEIGHT);

        utoa(frame_count_u8, text, 10);
        display_draw_text(DEBUG_TEXT_X, DEBUG_FPS_Y, DEBUG_TEXT_SIZE, text);

        utoa(max_frame_ms_u16, text, 10);
        display_draw_text(DEBUG_TEXT_X, DEBUG_MAX_FRAME_Y, DEBUG_TEXT_SIZE, text);

        window_start_u32 = now_u32;
        frame_count_u8 = 0U;
        max_frame_ms_u16 = 0U;
    }
}

#endif /* DEBUGGING_MODE */
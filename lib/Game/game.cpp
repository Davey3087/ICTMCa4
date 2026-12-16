#include <Arduino.h>
#include "game.h"
#include "nunchuk.h"
#include "display.h"
#include "brightness.h"
#include "timer.h"
#include "jake.h"
#include "game_over.h"
#include "jake_ui.h"
#include "game_ui.h"
#include "train.h"
#include "startscreen.h"
#include "ir_receiver.h"
#include "routeplanner.h"
#include "protocol_handler.h"
#include "ir_sender.h"
#include "ir_send_queue.h"
#include "frame_decoder.h"
#include "debug.h"

// Nunchuk is read every 10 ms (100 hz)
#define INPUT_INTERVAL_MS   (10U)

// Trains move every 10 ms (100 hz)
// Still only drawn every RENDER_INTERVAL_MS
#define TRAIN_INTERVAL_MS   (10U)

// Screen is redrawn every 50 ms (20 FPS)
#define RENDER_INTERVAL_MS  (50U)

// Maximum backlog of train steps that is caught up after a slow loop
#define TRAIN_MAX_LAG_MS    (100U)

static uint32_t last_input_time_u32 = 0;
static uint32_t last_train_time_u32 = 0;
static uint32_t last_render_time_u32 = 0;

// Init state to lobby
game_state_t current_state = STATE_LOBBY;

void game_init()
{
    // Init display
    display_init();

    // Init nunchuk
    nunchuk_init();

    // Init timer
    timer_init();

    // Init brightness control
    brightness_init();

    // Init IR receiver
    ir_receiver_init();

    // Start in lobby state
    current_state = STATE_LOBBY;

    // Clear display
    clear_display();

    // Init start screen
    startscreen_init();

    // Init IR LED
    led_init();

    // Start protocol handler
    send_queue_push(188995);
    protocol_start();
}

void game_update()
{
    // Update brightness constantly across all states
    brightness_update();

    // Handle state machine logic
    switch (current_state)
    {
        case STATE_LOBBY:
            nunchuk_update();

            // Handle role selection
            startscreen_update();

            // Only start once a role has been chosen
            if (nunchuk_is_z_button_pressed() && (startscreen_get_role() != ROLE_NONE))
            {
                clear_display();

                if (startscreen_get_role() == ROLE_JAKE)
                {
                    // Init game on start
                    train_init();
                    jake_reset_position();
                    jake_ui_reset();

                    game_draw_ui();
                    jake_ui_draw();
                    jake_ui_draw_jake_position();

                    const uint32_t now_u32 = timer_get_millis();
                    last_input_time_u32 = now_u32;
                    last_train_time_u32 = now_u32;
                    last_render_time_u32 = now_u32;

                    current_state = STATE_GAME;
                }
                else if (startscreen_get_role() == ROLE_ROUTEPLANNER)
                {
                    routeplanner_init();
                    current_state = STATE_ROUTEPLANNER;
                }
            }
            break;

        case STATE_GAME:
        {
            // Store received IR frames
            uint32_t ir_frame_u32;
            while (ir_receiver_get_new(&ir_frame_u32))
            {
                frame_update(ir_frame_u32);
            }

            const uint32_t current_time_u32 = timer_get_millis();

            // Poll nunchuk at a fixed interval, seperate from drawing to avoid input lag
            if ((current_time_u32 - last_input_time_u32) >= INPUT_INTERVAL_MS)
            {
                last_input_time_u32 = current_time_u32;
                nunchuk_update();

                // Check for train spawn command
                train_check_nunchuk_input();

                // Moves one lane per new joystick push
                jake_update_position();
            }

            // Move trains at a fixed interval
            // Catch up on train movement if the loop was slow
            if ((current_time_u32 - last_train_time_u32) > TRAIN_MAX_LAG_MS)
            {
                last_train_time_u32 = current_time_u32 - TRAIN_MAX_LAG_MS;
            }

            while ((current_time_u32 - last_train_time_u32) >= TRAIN_INTERVAL_MS)
            {
                last_train_time_u32 += TRAIN_INTERVAL_MS;
                train_update();
            }

            // Check for collision with trains
            if (train_check_collision(jake_get_position()))
            {
                current_state = STATE_GAME_OVER;
                gameover_show();
                break;
            }

            // Drawing at 20 fps
            if ((current_time_u32 - last_render_time_u32) >= RENDER_INTERVAL_MS)
            {
                last_render_time_u32 = current_time_u32;

                // Redraw lane lines
                game_draw_lines();

                // Draw jake and trains
                jake_ui_draw_jake_position();
                train_draw_all();

#if DEBUGGING_MODE
                debug_update(current_time_u32);
#endif
            }
            break;
        }

        case STATE_ROUTEPLANNER:
            nunchuk_update();
            if (routeplanner_update())
            {
                current_state = STATE_GAME_OVER;
            }
            break;

        case STATE_GAME_OVER:
            nunchuk_update();
            
            // Check for reset command to go back to Lobby or restart game
            if (gameover_check_z_button())
            {
                game_reset();
            }
            break;
    }
}

void game_reset()
{
    clear_display();
    current_state = STATE_LOBBY;
    ir_receiver_flush();
    startscreen_init();
}
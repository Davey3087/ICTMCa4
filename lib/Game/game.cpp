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

#define GAME_UPDATE_DELAY 100U

static uint32_t last_game_update_time_u32 = 0;

// Init state to lobby
game_state_t current_state = STATE_LOBBY;

// Last received IR frame
static uint32_t received_frame_u32 = 0;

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
            while (ir_receiver_read(&ir_frame_u32))
            {
                received_frame_u32 = ir_frame_u32;

                for (int8_t i = IR_FRAME_BITS - 1; i >= 0; i--)
                {
                    Serial.print((received_frame_u32 & (1UL << i)) ? '1' : '0');
                }
                Serial.println();
            }

            uint32_t current_time_u32 = timer_get_millis();
            if ((current_time_u32 - last_game_update_time_u32) < GAME_UPDATE_DELAY)
            {
                return;
            }
            last_game_update_time_u32 = current_time_u32;

            // Update nunchuk
            nunchuk_update();

            // Check for train spawn command
            train_check_nunchuk_input();

            // Update trains
            train_update();

            // Redraw lane lines
            game_draw_lines();

            // Update Jake's position
            jake_update_position();
            jake_ui_draw_jake_position();

            // Check for collision with trains
            if (train_check_collision(jake_get_position()))
            {
                current_state = STATE_GAME_OVER;
                gameover_show();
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
    startscreen_init();
}
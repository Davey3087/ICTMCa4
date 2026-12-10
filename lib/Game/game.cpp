#include <Arduino.h>
#include "game.h"
#include "nunchuk.h"
#include "display.h"
#include "cursor.h"
#include "brightness.h"
#include "timer.h"
#include "JakePosition.h"
#include "gameover.h"
#include "JakeUI.h"
#include "GameUI.h"
#include "train.h"
#include "startscreen.h"
#include "irreceiver.h"
#include "routeplanner.h"
#include "LED.h"
#include "protocolHandler.h"

#define baudrate 115200U
#define game_update_delay 100U

static uint32_t last_game_update_time = 0;

// Init state to lobby
GameState_t current_state = STATE_LOBBY;

// Last received IR frame
static uint32_t received_frame = 0;

void game_init()
{
    // Init serial
    Serial.begin(baudrate);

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

    clear_display();

    // Init start screen
    startscreen_init();

    // Init IR-Led
    LEDinit();

    //init protocol handler
    startProtocol();
}

void game_update()
{
    // Update brightness constantly across all states
    read_brightness_from_potentiometer();

    // Update protocol handler
    sendProtocol();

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
                    reset_jake_position();
                    reset_jake_ui();

                    draw_game_ui();
                    draw_jake_ui();
                    display_jake_position();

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
            uint32_t ir_frame;
            while (ir_receiver_read(&ir_frame))
            {
                received_frame = ir_frame;

                for (int8_t i = IR_FRAME_BITS - 1; i >= 0; i--)
                {
                    Serial.print((received_frame & (1UL << i)) ? '1' : '0');
                }
                Serial.println();
            }

            uint32_t current_time = timer_get_millis();
            if ((current_time - last_game_update_time) < game_update_delay)
            {
                return;
            }
            last_game_update_time = current_time;

            // Update nunchuk
            nunchuk_update();

            // Check for train spawn command
            train_check_nunchuk_input();

            // Update trains
            train_update();

            // Redraw lane lines
            draw_lane_lines();

            // Update Jake's position
            update_jake_position();
            display_jake_position();
            draw_jake_position();

            // Check for collision with trains
            if (train_check_collision(jake_position))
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
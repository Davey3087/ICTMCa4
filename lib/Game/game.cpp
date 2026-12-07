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

#define baudrate 115200U
#define game_update_delay 100U

static uint32_t last_game_update_time = 0;

static bool is_game_over = false;

// Last received IR frame
static uint32_t received_frame = 0;

void game_init()
{
    // Init serial
    Serial.begin(baudrate);

    // Init display
    display_init();

    // Init train
    train_init();
  
    // Draw start screen
    startscreen_init();

    // Init nunchuk
    nunchuk_init();

    // Init timer
    timer_init();

    // Init brightness control
    brightness_init();

    // Init IR receiver
    ir_receiver_init();

    // Init Jake's position
    display_jake_position();

    // Draw game UI
    draw_game_ui();

    // Init Jake UI
    draw_jake_ui();

}

void game_update()
{
    // Store received IR frames
    uint32_t ir_frame;
    while (ir_receiver_read(&ir_frame))
    {
        received_frame = ir_frame;

        // Print the received frame in binary in serial
        for (int8_t i = IR_FRAME_BITS - 1; i >= 0; i--)
        {
            Serial.print((received_frame & (1UL << i)) ? '1' : '0');
        }
        Serial.println();
    }

    // Check for game over condition
    if (!is_game_over && gameover_check_serial_input())
    {
        gameover_show();
        is_game_over = true;
    }
    // Update brightness
    read_brightness_from_potentiometer();

    uint32_t current_time = timer_get_millis();

    if ((current_time - last_game_update_time) < game_update_delay)
    {
        return;
    }

    last_game_update_time = current_time;

    // Update nunchuk
    nunchuk_update();

    // Only update if game state is not game over
    if (is_game_over)
    {
        // Check for reset command
        if (gameover_check_z_button())
        {
            game_reset();
        }
    }
    else
    {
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
            is_game_over = true;
            gameover_show();
        }
    }
}

void game_reset()
{
    clear_display();
    train_init();
    reset_jake_position();
    reset_jake_ui();
    
    draw_game_ui();
    draw_jake_ui();
    draw_jake_position();

    is_game_over = false;
}
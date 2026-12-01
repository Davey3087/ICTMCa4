#include <Arduino.h>
#include "game.h"
#include "nunchuk.h"
#include "display.h"
#include "cursor.h"
#include "brightness.h"
#include "timer.h"
#include "JakePosition.h"

#define baudrate 115200U
#define game_update_delay 100U

static uint32_t last_game_update_time = 0;

void game_init()
{
    // Init serial
    Serial.begin(baudrate);

    // Init display
    display_init();

    // Init cursor
    cursor_init();

    // Init nunchuk
    nunchuk_init();

    // Init timer
    timer_init();

    // Init brightness control
    brightness_init();

    // Init Jake's position
    display_jake_position();
}

void game_update()
{
    uint32_t current_time = timer_get_millis();

    if ((current_time - last_game_update_time) < game_update_delay)
    {
        return;
    }
    last_game_update_time = current_time;

    // Update nunchuk
    nunchuk_update();

    // Update Jake's position
    update_jake_position();
    display_jake_position();

    // Update cursor position
    cursor_update();

    // Update brightness
    read_brightness_from_potentiometer();
}
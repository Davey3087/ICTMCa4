#include <Arduino.h>
#include <NintendoExtensionCtrl.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include "brightness.h"
#include "timer.h"
#include "LED.h"
#include "receiver.h"
#include "protocolHandler.h"

#define cursor_step_size 10U
#define cursor_radius 10U
#define cursor_startx 160U
#define cursor_starty 120U
#define cursor_update_delay 100U

#define purple ILI9341_PURPLE
#define orange ILI9341_ORANGE

#define nunchuk_left 3U
#define nunchuk_right 252U
#define nunchuk_up 253U
#define nunchuk_down 2U

#define baudrate 115200U

#define nunchuk_polling_delay 1000U

#define lcd_y_max 240
#define lcd_x_max 320
#define lcd_y_min 0
#define lcd_x_min 0
#define lcd_edge_buffer 5
#define lcd_rotation 1U
#define lcd_pin_cs 10U
#define lcd_pin_dc 9U

// Init nunchuk and display
Nunchuk nunchuk;
Adafruit_ILI9341 tft(lcd_pin_cs, lcd_pin_dc);

// Cursor position
int16_t cursor_pos_x = cursor_startx;
int16_t cursor_pos_y = cursor_starty;

// For timer
uint32_t last_cursor_update_time = 0;


void update_cursor_position();
void check_cursor_bounds();

// Init serial, display and nunchuk
void setup()
{

    //Testcode for checking functioning LED
    LEDinit();
    //End of testcode



    // Init serial
    //Serial.begin(baudrate);

    // Init nunchuk
    nunchuk.begin();

    // Init display
    tft.begin();
    tft.setRotation(lcd_rotation);
    tft.fillScreen(purple);
    tft.fillCircle(cursor_pos_x, cursor_pos_y, cursor_radius, orange);

    // Wait for nunchuk to connect
    while (!nunchuk.connect()) {
        Serial.println(F("Nunchuk not found. Please check wiring."));
        delay(nunchuk_polling_delay);
    }
    Serial.println(F("Nunchuk found!"));

    // Init timer
    timer_init();

    // Init brightness
    brightness_init();
}

int main()
{
    // Init Arduino and call setup
    init();
    setup();


    for(; ;)
    {
        if ((timer_get_millis() - last_cursor_update_time) >= cursor_update_delay)
        {
            last_cursor_update_time = timer_get_millis();

            // Update nunchuk data
            nunchuk.update();

            // Update cursor position based on nunchuk input
            update_cursor_position();

            // LCD brightness control
            read_brightness_from_potentiometer();
        }
            sendProtocol();
    }
    return 0;
}

// Handle nunchuk input and update cursor position
void update_cursor_position()
{
    int16_t old_cursor_pos_x = cursor_pos_x;
    int16_t old_cursor_pos_y = cursor_pos_y;

    // Handle X-axis
    switch (nunchuk.joyX())
    {
        case nunchuk_left:
            cursor_pos_x = cursor_pos_x - cursor_step_size;
            break;
        case nunchuk_right:
            cursor_pos_x = cursor_pos_x + cursor_step_size;
            break;
        default:
            break;
    }

    // Handle Y-axis
    switch (nunchuk.joyY())
    {
        case nunchuk_down:
            cursor_pos_y = cursor_pos_y + cursor_step_size;
            break;
        case nunchuk_up:
            cursor_pos_y = cursor_pos_y - cursor_step_size;
            break;
        default:
            break;
    }

    // Only update display if postion has changed
    if ((cursor_pos_x != old_cursor_pos_x) || (cursor_pos_y != old_cursor_pos_y))
    {
        // Check if cursor is out of bounds and correct
        check_cursor_bounds();

        // Draw cursor on display
        tft.fillCircle(old_cursor_pos_x, old_cursor_pos_y, cursor_radius, purple);
        tft.fillCircle(cursor_pos_x, cursor_pos_y, cursor_radius, orange);
    }
   
}

// Check if cursor is out of bounds and correct
void check_cursor_bounds()
{

    if (cursor_pos_x > lcd_x_max)
    {
        cursor_pos_x = lcd_x_max - lcd_edge_buffer;
    }

    if (cursor_pos_x < lcd_x_min)
    {
        cursor_pos_x = lcd_x_min + lcd_edge_buffer;
    }

    if (cursor_pos_y < lcd_y_min)
    {
        cursor_pos_y = lcd_y_min + lcd_edge_buffer;
    }

    if (cursor_pos_y > lcd_y_max)
    {
        cursor_pos_y = lcd_y_max - lcd_edge_buffer;
    }
}
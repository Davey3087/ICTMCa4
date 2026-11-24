#include <Arduino.h>
#include <NintendoExtensionCtrl.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#define stapgrootte 10
#define radius
#define paars ILI9341_PURPLE
#define oranje ILI9341_ORANGE
#define startx 160
#define starty 120
#define left 3
#define right 252
#define up 253
#define down 2

Nunchuk nunchuk;
Adafruit_ILI9341 tft(10,9);

int16_t x = startx;
int16_t y = starty;



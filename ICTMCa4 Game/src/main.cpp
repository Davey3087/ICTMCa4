#include <Arduino.h>
#include <NintendoExtensionCtrl.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#define stapgrootte 10
#define radius 10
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

void setup()
{
    Serial.begin(115200);
    nunchuk.begin();
    tft.begin();
    tft.setRotation(1);
    tft.fillScreen(paars);
    tft.fillCircle(x, y, radius, oranje);

    while (!nunchuk.connect()) {
        Serial.println(F("Nunchuk not found. Please check wiring."));
        delay(1000);
    }
    Serial.println(F("Nunchuk found!"));
}

int main()
{
    init();
    setup();

    return 0;
}
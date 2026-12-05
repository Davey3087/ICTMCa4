#include <Arduino.h>
#include <NintendoExtensionCtrl.h>
#include "nunchuk.h"

#define nunchuk_left 3U
#define nunchuk_right 252U
#define nunchuk_up 253U
#define nunchuk_down 2U

#define nunchuk_polling_delay 1000U

static Nunchuk nunchuk;

void nunchuk_init()
{
    nunchuk.begin();

    while (!nunchuk.connect())
    {
        Serial.println(F("Nunchuk not found. Please check wiring."));
        delay(nunchuk_polling_delay);
    }
    Serial.println(F("Nunchuk found!"));
}

void nunchuk_update()
{
    nunchuk.update();
}

int8_t nunchuk_get_x_delta()
{
    uint8_t joyX = nunchuk.joyX();
    if (joyX == nunchuk_left)
    {
        return -1;
    }
    else if (joyX == nunchuk_right)
    {
        return 1;
    }
    return 0;
}

int8_t nunchuk_get_y_delta()
{
    uint8_t joyY = nunchuk.joyY();
    if (joyY == nunchuk_up)
    {
        return -1;
    }
    else if (joyY == nunchuk_down)
    {
        return 1;
    }
    return 0;
}

bool nunchuk_is_c_button_pressed()
{
    return nunchuk.buttonC();
}

bool nunchuk_is_z_button_pressed()
{
    return nunchuk.buttonZ();
}
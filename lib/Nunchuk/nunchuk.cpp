/** 
 * @file nunchuk.cpp
 *
 * @brief Wii nunchuk input via NintendoExtensionCrtl lib
 */

#include <Arduino.h>
#include <NintendoExtensionCtrl.h>
#include "nunchuk.h"

#define NUNCHUK_LEFT                (3U)
#define NUNCHUK_RIGHT               (252U)
#define NUNCHUK_UP                  (253U)
#define NUNCHUK_DOWN                (2U)

#define NUNCHUK_POLLING_DELAY_MS   (1000U)

static Nunchuk nunchuk;


/*!
 * @brief Start the nunchuk and wait until it connects
 */
void nunchuk_init()
{
    nunchuk.begin();

    while (!nunchuk.connect())
    {
        Serial.println(F("Nunchuk not found. Please check wiring."));
        delay(NUNCHUK_POLLING_DELAY_MS);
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
    if (joyX == NUNCHUK_LEFT)
    {
        return -1;
    }
    else if (joyX == NUNCHUK_RIGHT)
    {
        return 1;
    }
    return 0;
}

int8_t nunchuk_get_y_delta()
{
    uint8_t joyY = nunchuk.joyY();
    if (joyY == NUNCHUK_UP)
    {
        return -1;
    }
    else if (joyY == NUNCHUK_DOWN)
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
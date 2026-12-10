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

#define NUNCHUK_POLLING_DELAY_MS    (1000U)

static Nunchuk nunchuk;

/*!
 * @brief Start the nunchuk and wait until it connects
 */
void nunchuk_init(void)
{
    nunchuk.begin();

    while (!nunchuk.connect())
    {
        Serial.println(F("Nunchuk not found. Please check wiring."));
        delay(NUNCHUK_POLLING_DELAY_MS);
    }

    Serial.println(F("Nunchuk found!"));
}

/*!
 * @brief Read new data from nunchuk
 */
void nunchuk_update(void)
{
    nunchuk.update();
}

/*!
 * @brief Horizontal joystick input. -1 = left, 1 = right, otherwise 0.
 */
int8_t nunchuk_get_x_delta(void)
{
    const uint8_t joy_x_u8 = nunchuk.joyX();
    int8_t delta_i8 = 0;

    if (NUNCHUK_LEFT == joy_x_u8)
    {
        delta_i8 = -1;
    }
    else if (NUNCHUK_RIGHT == joy_x_u8)
    {
        delta_i8 = 1;
    }

    return delta_i8;
}


/*!
 * @brief Vertical joystick input. -1 = up, 1 = down, otherwise 0.
 */
int8_t nunchuk_get_y_delta(void)
{
    const uint8_t joy_y_u8 = nunchuk.joyY();
    int8_t delta_i8 = 0;

    if (NUNCHUK_UP == joy_y_u8)
    {
        delta_i8 = -1;
    }
    else if (NUNCHUK_DOWN == joy_y_u8)
    {
        delta_i8 = 1;
    }

    return delta_i8;
}

/*!
 * @brief True while C is held
 */
bool nunchuk_is_c_button_pressed(void)
{
    return nunchuk.buttonC();
}

/*!
 * @brief True while Z is held
 */
bool nunchuk_is_z_button_pressed(void)
{
    return nunchuk.buttonZ();
}
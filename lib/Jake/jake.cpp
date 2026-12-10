/** @file jake.cpp
 *
 * @brief Jake's lane position, moved with the nunchuk joystick.
 */

#include <Arduino.h>
#include "jake.h"
#include "nunchuk.h"
#include "train.h"

#define JAKE_START_POSITION     (2)
#define JAKE_MAX_POSITION       (4)
#define JAKE_MIN_POSITION       (0)
#define DIRECTION_LEFT          (-1)
#define DIRECTION_RIGHT         (1)

// Initialize Jake's position to the starting position
static int8_t jake_position_u8 = JAKE_START_POSITION;

/*!
 * @brief Move Jake one lane left or right on a new joystick push
 */
int8_t jake_update_position()
{
    // store the previous direction to prevent Jake from moving multiple times in the same input
    static int8_t previous_direction_i8 = 0; 

    const int8_t direction_i8 = nunchuk_get_x_delta();

    if (direction_i8 != 0 && previous_direction_i8 == 0)
    {
        if (direction_i8 == DIRECTION_LEFT && (jake_position_u8 > JAKE_MIN_POSITION))
        {
            if (!train_check_collision(jake_position_u8 - 1))
            {
                jake_position_u8--;
            }
        }
        else if (direction_i8 == DIRECTION_RIGHT && (jake_position_u8 < JAKE_MAX_POSITION))
        {
            if (!train_check_collision(jake_position_u8 + 1))
            {
                jake_position_u8++;
            }
        }
    }

    previous_direction_i8 = direction_i8;

    return jake_position_u8;
}

/*!
 * @brief Put Jake back in the start lane.
 */
void jake_reset_position(void)
{
    jake_position_u8 = JAKE_START_POSITION;
}

/*!
 * @brief Jake's current lane.
 */
int8_t jake_get_position(void)
{
    return jake_position_u8;
}
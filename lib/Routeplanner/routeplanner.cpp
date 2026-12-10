/** 
 * @file routeplanner.cpp
 *
 * @brief Routeplanner screen, animated trains, score, etc.
 */

#include "routeplanner.h"
#include "nunchuk.h"
#include "game_ui.h"
#include "jake_ui.h"
#include "game_over.h"

#define ROUTEPLANNER_LABEL              ("RP")
#define ROUTEPLANNER_START_POSITION     (2)
#define ROUTEPLANNER_MIN_POSITION       (0)
#define ROUTEPLANNER_MAX_POSITION       (4)

static bool check_z_button_pressed(void);

static int8_t routeplanner_position_u8 = ROUTEPLANNER_START_POSITION;

// Store the previous direction so one joystick push moves only one lane
static int8_t previous_direction_u8 = 0;

// Z is still held when this screen opens
// So start as pressed to only react to a new press
static bool b_last_z_button_state = true;

/*!
 * @brief Reset the routeplanner state and draw the screen
 */
void routeplanner_init(void)
{
    routeplanner_position_u8 = ROUTEPLANNER_START_POSITION;
    previous_direction_u8 = 0;
    b_last_z_button_state = true;

    // Looks like jake_ui but this is just a start so you can continue from here
    jake_ui_reset();
    game_draw_ui();
    jake_ui_draw();
    jake_ui_draw_player_position(routeplanner_position_u8, ROUTEPLANNER_LABEL);
}

/*!
 * @brief Handle nunchuk input for the routeplanner
 */
bool routeplanner_update(void)
{
    const int8_t direction_u8 = nunchuk_get_x_delta();

    if ((direction_u8 != 0) && (previous_direction_u8 == 0))
    {
        if ((direction_u8 < 0) && 
                (routeplanner_position_u8 > ROUTEPLANNER_MIN_POSITION))
        {
            routeplanner_position_u8--;
        }
        else if ((direction_u8 > 0) && 
                (routeplanner_position_u8 < ROUTEPLANNER_MAX_POSITION))
        {
            routeplanner_position_u8++;
        }
        else
        {
            // Already at the edge, stay in the same lane
        }

        jake_ui_draw_player_position(routeplanner_position_u8, ROUTEPLANNER_LABEL);
    }

    previous_direction_u8 = direction_u8;

    // For now "Z" goes to the game over screen to avoid a softlock and this still needs to be changed
    if (check_z_button_pressed())
    {
        gameover_show();
        return true;
    }

    return false;
}

/*!
 * @brief True when Z goes from released to pressed
 */
static bool check_z_button_pressed(void)
{
    bool b_z_button_state = nunchuk_is_z_button_pressed();
    bool b_z_button_pressed = (b_z_button_state && !b_last_z_button_state);
    b_last_z_button_state = b_z_button_state;
    return b_z_button_pressed;
}
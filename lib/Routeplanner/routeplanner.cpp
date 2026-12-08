#include "routeplanner.h"
#include "nunchuk.h"
#include "GameUI.h"
#include "JakeUI.h"
#include "gameover.h"

#define routeplanner_label "RP"
#define routeplanner_start_position 2
#define routeplanner_min_position 0
#define routeplanner_max_position 4

static bool check_z_button_pressed(void);

static int8_t routeplanner_position = routeplanner_start_position;

// Store the previous direction so one joystick push moves only one lane
static int8_t previous_direction = 0;

// Z is still held when this screen opens, so start as pressed to only react to a new press
static bool last_z_button_state = true;

void routeplanner_init(void)
{
    routeplanner_position = routeplanner_start_position;
    previous_direction = 0;
    last_z_button_state = true;

    // Looks like JakeUI but this is just a start so you can continue from here
    reset_jake_ui();
    draw_game_ui();
    draw_jake_ui();
    draw_player_position(routeplanner_position, routeplanner_label);
}

bool routeplanner_update(void)
{
    int8_t direction = nunchuk_get_x_delta();

    if (direction != 0 && previous_direction == 0)
    {
        if (direction < 0 && routeplanner_position > routeplanner_min_position)
        {
            routeplanner_position--;
        }
        else if (direction > 0 && routeplanner_position < routeplanner_max_position)
        {
            routeplanner_position++;
        }

        draw_player_position(routeplanner_position, routeplanner_label);
    }

    previous_direction = direction;

    // For now "Z" goes to the game over screen to avoid a softlock and this still needs to be changed
    if (check_z_button_pressed())
    {
        gameover_show();
        return true;
    }

    return false;
}

static bool check_z_button_pressed(void)
{
    bool z_button_state = nunchuk_is_z_button_pressed();
    bool z_button_pressed = (z_button_state && !last_z_button_state);
    last_z_button_state = z_button_state;
    return z_button_pressed;
}


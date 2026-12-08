#include "routeplanner.h"
#include "nunchuk.h"
#include "GameUI.h"
#include "JakeUI.h"

#define routeplanner_label "RP"
#define routeplanner_start_position 2
#define routeplanner_min_position 0
#define routeplanner_max_position 4

static int8_t routeplanner_position = routeplanner_start_position;

// Store the previous direction so one joystick push moves only one lane
static int8_t previous_direction = 0;

void routeplanner_init(void)
{
    routeplanner_position = routeplanner_start_position;
    previous_direction = 0;

    // Looks like JakeUI but this is just a start so you can continue from here
    reset_jake_ui();
    draw_game_ui();
    draw_jake_ui();
    draw_player_position(routeplanner_position, routeplanner_label);
}

void routeplanner_update(void)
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
}

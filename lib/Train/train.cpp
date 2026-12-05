#include <Arduino.h>
#include "train.h"
#include "display.h"
#include "nunchuk.h"
#include "JakePosition.h"

#define lane_count 5U
#define train_max_count 10U

// Train dimensions
#define train_width 24
#define train_height 36
#define train_spacing 6
#define train_connector_width 6

// Train movement in pixels per update 
#define train_step 5

// Minimum space above a train before a new train can be spawned in the same lane
#define train_spawn_margin 10

// Jake hitbox
#define jake_hitbox_top 218
#define jake_hitbox_bottom 230

typedef struct
{
    bool active;
    uint8_t lane;
    train_type_t type;
    int16_t y;
} train_t;

// Middle x position of each lane
static const int16_t lane_x_positions[lane_count] = { 27, 71, 115, 159, 203};

// Array to hold active trains
static train_t trains[train_max_count];

// Function to calculate the height of a train based on its type
static const uint16_t train_total_height(train_type_t type)
{
    return (int16_t)type * train_height + ((int16_t)type - 1) * train_spacing;
}

void train_draw(const train_t *train, int16_t old_y)
{
    int16_t left_x = lane_x_positions[train->lane] - train_width / 2;
    int16_t right_x = left_x + train_width - 1;
    int16_t new_y = train->y;

    int16_t connecter_left_x = lane_x_positions[train->lane] - train_connector_width / 2;
    int16_t connecter_right_x = connecter_left_x + train_connector_width - 1;

    // Erase old train positions
    for (uint8_t cabin = 0; cabin < (uint8_t)train->type; cabin++)
    {
        int16_t old_cabin_y = old_y + cabin * (train_height + train_spacing);

        // Erase old top & bottom horizontal lines of cabin
        display_erase_fast_h_line(left_x, old_cabin_y, train_width);
        display_erase_fast_h_line(left_x, old_cabin_y + train_height - 1, train_width);

        // Erase only top segments of vertical lines of cabin
        display_erase_fast_v_line(left_x, old_cabin_y + 1, train_step);
        display_erase_fast_v_line(right_x, old_cabin_y + 1, train_step);

        // Erase old connector segments
        if (cabin < (uint8_t)train->type - 1)
        {
            int16_t old_connector_y = old_cabin_y + train_height;
            display_erase_fast_v_line(connecter_left_x, old_connector_y, train_step);
            display_erase_fast_v_line(connecter_right_x, old_connector_y, train_step);
        }
    }

    // Draw new train positions
    for (uint8_t cabin = 0; cabin < (uint8_t)train->type; cabin++)
    {
        int16_t old_cabin_y = old_y + cabin * (train_height + train_spacing);
        int16_t new_cabin_y = new_y + cabin * (train_height + train_spacing);

        // Draw new bottom segments of vertical lines of cabin
        display_draw_fast_v_line(left_x, old_cabin_y + train_height - 1, train_step);
        display_draw_fast_v_line(right_x, old_cabin_y + train_height - 1, train_step);

        // Draw new top & bottom horizontal lines of cabin
        display_draw_fast_h_line(left_x, new_cabin_y, train_width);
        display_draw_fast_h_line(left_x, new_cabin_y + train_height - 1, train_width);

        // Draw new connector segments
        if (cabin < (uint8_t)train->type - 1)
        {
            int16_t new_connector_y = new_cabin_y + train_height;
            display_draw_fast_v_line(connecter_left_x, new_connector_y, train_spacing);
            display_draw_fast_v_line(connecter_right_x, new_connector_y, train_spacing);
        }
    }
}

void train_remove(const train_t *train, int16_t pos_y)
{
    int16_t left_x = lane_x_positions[train->lane] - train_width / 2;
    int16_t right_x = left_x + train_width - 1;

    for (uint8_t cabin = 0; cabin < (uint8_t)train->type; cabin++)
    {
        int16_t cabin_y = pos_y + cabin * (train_height + train_spacing);

        // Erase top & bottom horizontal lines of cabin
        display_erase_fast_h_line(left_x, cabin_y, train_width);
        display_erase_fast_h_line(left_x, cabin_y + train_height - 1, train_width);

        // Erase vertical lines of cabin
        display_erase_fast_v_line(left_x, cabin_y + 1, train_height - 2);
        display_erase_fast_v_line(right_x, cabin_y + 1, train_height - 2);

        // Erase connectors
        if (cabin < (uint8_t)train->type - 1)
        {
            int16_t connector_left_x = lane_x_positions[train->lane] - train_connector_width / 2;
            int16_t connector_right_x = connector_left_x + train_connector_width - 1;
            int16_t connector_y = cabin_y + train_height;

            display_erase_fast_v_line(connector_left_x, connector_y, train_spacing);
            display_erase_fast_v_line(connector_right_x, connector_y, train_spacing);
        }
    }
}

void train_init(void)
{
    for (uint8_t i = 0; i < train_max_count; i++)
    {
        trains[i].active = false;
    }
}

bool train_spawn(uint8_t lane, train_type_t type)
{
    // Check if lane and type are valid
    if (lane >= lane_count || type < TRAIN_SINGLE || type > TRAIN_TRIPLE)
    {
        return false;
    }

    // Spawn point is just above screen
    int16_t spawn_y = -train_total_height(type);


    // Dont spawn into a lane if there is a train at the top
    for (uint8_t i = 0; i < train_max_count; i++)
    {
        if (trains[i].active && trains[i].lane == lane && trains[i].y < train_spawn_margin)
        {
            return false;
        }
    }

    for (uint8_t i = 0; i < train_max_count; i++)
    {
        if (!trains[i].active)
        {
            trains[i].active = true;
            trains[i].lane = lane;
            trains[i].type = type;
            trains[i].y = spawn_y;
            return true;
        }
    }

    return false;
}

void train_update(void)
{
    for (uint8_t i = 0; i < train_max_count; i++)
    {
        train_t *train = &trains[i];

        // Check if train is active
        if (!train->active)
        {
            continue;
        }

        int16_t old_y = train->y;
        train->y += train_step;

        if (train->y >= lcd_y_max)
        {
            train_remove(train, old_y);
            train->active = false;
            continue;
        }

        train_draw(train, old_y); 
    }
}

// TEMPORARY. This function will be removed once placing via IR is implemented
void train_check_nunchuk_input(void)
{
    static bool last_c_button_state = false;
    static bool last_z_button_state = false;

    bool c_button_state = nunchuk_is_c_button_pressed();
    bool z_button_state = nunchuk_is_z_button_pressed();

    if (c_button_state && !last_c_button_state)
    {
        train_spawn((uint8_t)jake_position, TRAIN_SINGLE);
    }

    if (z_button_state && !last_z_button_state)
    {
        train_spawn((uint8_t)jake_position, TRAIN_DOUBLE);
    }

    last_c_button_state = c_button_state;
    last_z_button_state = z_button_state;
}

bool train_check_collision(uint8_t lane)
{
    for (uint8_t i = 0; i < train_max_count; i++)
    {
        if (trains[i].active && trains[i].lane == lane)
        {
            int16_t train_top = trains[i].y;
            int16_t train_bottom = train_top + train_total_height(trains[i].type);

            if (train_bottom >= jake_hitbox_top && train_top <= jake_hitbox_bottom)
            {
                return true;
            }
        }
    }
    return false;
}
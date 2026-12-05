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

static void train_draw(const train_t *train)
{
    int16_t x = lane_x_positions[train->lane];
    
    for (uint8_t cabin = 0; cabin < (uint8_t)train->type; cabin++)
    {
        int16_t y = train->y + cabin * (train_height + train_spacing);
        display_fill_rect(x - train_width / 2, y, train_width, train_height);

        if (cabin < (uint8_t)train->type - 1)
        {
            display_fill_rect(x - train_connector_width / 2, y + train_height, train_connector_width, train_spacing);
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

        int16_t x = lane_x_positions[train->lane];
        int16_t old_y = train->y;
        train->y += train_step;

        if (train->y >= lcd_y_max)
        {
            display_erase_rect(x - train_width / 2, old_y, train_width, train_total_height(train->type));
            train->active = false;
            continue;
        }

        display_erase_rect(x - train_width / 2, old_y, train_width, train_total_height(train->type));
        train_draw(train); 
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


/**
 * @file train.cpp
 *
 * @brief Spawns, moves, draws and removes trains, and detects collisions.
 * 
 */

#include <Arduino.h>
#include "train.h"
#include "display.h"
#include "nunchuk.h"
#include "jake.h"

#define LANE_COUNT              (5U)
#define TRAIN_MAX_COUNT         (10U)

// Train dimensions
#define TRAIN_WIDTH             (24)
#define TRAIN_HEIGHT            (36)
#define TRAIN_SPACING           (6)
#define TRAIN_CONNECTOR_WIDTH   (6)

// Train movement in pixels per update 
#define TRAIN_STEP              (5)

// Minimum space above a train before a new train can be spawned in the same lane
#define TRAIN_SPAWN_MARGIN      (10)

// Jake hitbox
#define JAKE_HITBOX_TOP         (218)
#define JAKE_HITBOX_BOTTOM      (230)

typedef struct
{
    bool            b_active;
    uint8_t         lane;
    train_type_t    type;
    int16_t         pos_y;
} train_t;

// Middle x position of each lane
static const int16_t lane_x_positions[LANE_COUNT] = { 27, 71, 115, 159, 203};

// Array to hold active trains
static train_t trains[TRAIN_MAX_COUNT];

// Function to calculate the height of a train based on its type
static const uint16_t train_total_height(train_type_t type)
{
    return (int16_t)type * TRAIN_HEIGHT + ((int16_t)type - 1) * TRAIN_SPACING;
}

void train_draw(const train_t *train, int16_t old_y)
{
    int16_t left_x = lane_x_positions[train->lane] - TRAIN_WIDTH / 2;
    int16_t right_x = left_x + TRAIN_WIDTH - 1;
    int16_t new_y = train->y;

    int16_t connecter_left_x = lane_x_positions[train->lane] - TRAIN_CONNECTOR_WIDTH / 2;
    int16_t connecter_right_x = connecter_left_x + TRAIN_CONNECTOR_WIDTH - 1;

    // Erase old train positions
    for (uint8_t cabin = 0; cabin < (uint8_t)train->type; cabin++)
    {
        int16_t old_cabin_y = old_y + cabin * (TRAIN_HEIGHT + TRAIN_SPACING);

        // Erase old top & bottom horizontal lines of cabin
        display_erase_fast_h_line(left_x, old_cabin_y, TRAIN_WIDTH);
        display_erase_fast_h_line(left_x, old_cabin_y + TRAIN_HEIGHT - 1, TRAIN_WIDTH);

        // Erase only top segments of vertical lines of cabin
        display_erase_fast_v_line(left_x, old_cabin_y + 1, TRAIN_STEP);
        display_erase_fast_v_line(right_x, old_cabin_y + 1, TRAIN_STEP);

        // Erase old connector segments
        if (cabin < (uint8_t)train->type - 1)
        {
            int16_t old_connector_y = old_cabin_y + TRAIN_HEIGHT;
            display_erase_fast_v_line(connecter_left_x, old_connector_y, TRAIN_STEP);
            display_erase_fast_v_line(connecter_right_x, old_connector_y, TRAIN_STEP);
        }
    }

    // Draw new train positions
    for (uint8_t cabin = 0; cabin < (uint8_t)train->type; cabin++)
    {
        int16_t old_cabin_y = old_y + cabin * (TRAIN_HEIGHT + TRAIN_SPACING);
        int16_t new_cabin_y = new_y + cabin * (TRAIN_HEIGHT + TRAIN_SPACING);

        // Draw new bottom segments of vertical lines of cabin
        display_draw_fast_v_line(left_x, old_cabin_y + TRAIN_HEIGHT - 1, TRAIN_STEP);
        display_draw_fast_v_line(right_x, old_cabin_y + TRAIN_HEIGHT - 1, TRAIN_STEP);

        // Draw new top & bottom horizontal lines of cabin
        display_draw_fast_h_line(left_x, new_cabin_y, TRAIN_WIDTH);
        display_draw_fast_h_line(left_x, new_cabin_y + TRAIN_HEIGHT - 1, TRAIN_WIDTH);

        // Draw new connector segments
        if (cabin < (uint8_t)train->type - 1)
        {
            int16_t new_connector_y = new_cabin_y + TRAIN_HEIGHT;
            display_draw_fast_v_line(connecter_left_x, new_connector_y, TRAIN_SPACING);
            display_draw_fast_v_line(connecter_right_x, new_connector_y, TRAIN_SPACING);
        }
    }
}

void train_remove(const train_t *train, int16_t pos_y)
{
    int16_t left_x = lane_x_positions[train->lane] - TRAIN_WIDTH / 2;
    int16_t right_x = left_x + TRAIN_WIDTH - 1;

    for (uint8_t cabin = 0; cabin < (uint8_t)train->type; cabin++)
    {
        int16_t cabin_y = pos_y + cabin * (TRAIN_HEIGHT + TRAIN_SPACING);

        // Erase top & bottom horizontal lines of cabin
        display_erase_fast_h_line(left_x, cabin_y, TRAIN_WIDTH);
        display_erase_fast_h_line(left_x, cabin_y + TRAIN_HEIGHT - 1, TRAIN_WIDTH);

        // Erase vertical lines of cabin
        display_erase_fast_v_line(left_x, cabin_y + 1, TRAIN_HEIGHT - 2);
        display_erase_fast_v_line(right_x, cabin_y + 1, TRAIN_HEIGHT - 2);

        // Erase connectors
        if (cabin < (uint8_t)train->type - 1)
        {
            int16_t connector_left_x = lane_x_positions[train->lane] - TRAIN_CONNECTOR_WIDTH / 2;
            int16_t connector_right_x = connector_left_x + TRAIN_CONNECTOR_WIDTH - 1;
            int16_t connector_y = cabin_y + TRAIN_HEIGHT;

            display_erase_fast_v_line(connector_left_x, connector_y, TRAIN_SPACING);
            display_erase_fast_v_line(connector_right_x, connector_y, TRAIN_SPACING);
        }
    }
}

void train_init(void)
{
    for (uint8_t i = 0; i < TRAIN_MAX_COUNT; i++)
    {
        trains[i].active = false;
    }
}

bool train_spawn(uint8_t lane, train_type_t type)
{
    // Check if lane and type are valid
    if (lane >= LANE_COUNT || type < TRAIN_SINGLE || type > TRAIN_TRIPLE)
    {
        return false;
    }

    // Spawn point is just above screen
    int16_t spawn_y = -train_total_height(type);


    // Dont spawn into a lane if there is a train at the top
    for (uint8_t i = 0; i < TRAIN_MAX_COUNT; i++)
    {
        if (trains[i].active && trains[i].lane == lane && trains[i].y < TRAIN_SPAWN_MARGIN)
        {
            return false;
        }
    }

    for (uint8_t i = 0; i < TRAIN_MAX_COUNT; i++)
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
    for (uint8_t i = 0; i < TRAIN_MAX_COUNT; i++)
    {
        train_t *train = &trains[i];

        // Check if train is active
        if (!train->active)
        {
            continue;
        }

        int16_t old_y = train->y;
        train->y += TRAIN_STEP;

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
    for (uint8_t i = 0; i < TRAIN_MAX_COUNT; i++)
    {
        if (trains[i].active && trains[i].lane == lane)
        {
            int16_t train_top = trains[i].y;
            int16_t train_bottom = train_top + train_total_height(trains[i].type);

            if (train_bottom >= JAKE_HITBOX_TOP && train_top <= JAKE_HITBOX_BOTTOM)
            {
                return true;
            }
        }
    }
    return false;
}
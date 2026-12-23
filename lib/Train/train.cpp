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

// Maximum amount of different objects in the game (e.g. single train, double train, cargo train) 
#define OBJECT_AMOUNT           (7U)

// Train dimensions
#define TRAIN_WIDTH             (24)
#define TRAIN_HEIGHT            (36)
#define TRAIN_SPACING           (6)
#define TRAIN_CONNECTOR_WIDTH   (6)

// Train movement in pixels per logic step
#define TRAIN_STEP              (1)

// Minimum space above a train before a new train can be spawned in the same lane
#define TRAIN_SPAWN_MARGIN      (10)

// Jake hitbox
#define JAKE_HITBOX_TOP         (218)
#define JAKE_HITBOX_BOTTOM      (230)

uint8_t object_values[100];
uint8_t object_weights[OBJECT_AMOUNT];
uint8_t current_pos_u8 = 0;


//Struct for randomising the trains, has nothing to do with drawing/saving them
struct {
  uint8_t object_type_u8;
  uint8_t object_weight_u8;
} train_single, train_double, train_triple, might, tempus, dog, train_cargo;

typedef struct
{
    bool            b_active;
    uint8_t         lane_u8;
    train_type_t    type;
    int16_t         pos_y_u16;
    int16_t         drawn_y_i16;    // y position currently on screen
} train_t;

// Prototypes
static void train_draw(const train_t *p_train, int16_t old_y_i16);
static void train_remove(const train_t *p_train, int16_t pos_y_i16);

// Middle x position of each lane
static const int16_t lane_x_positions_u16[LANE_COUNT] = { 27, 71, 115, 159, 203};

// Array to hold active trains
static train_t trains[TRAIN_MAX_COUNT];

/*!
 * @brief Mark all train slots as free.
 */
void train_init(void)
{
    enterPhaseOne();
    changeWeights();

    for (uint8_t i = 0; i < TRAIN_MAX_COUNT; i++)
    {
        trains[i].b_active = false;
    }


}

//enterPhaseOne also counts as an init in some way
void enterPhaseOne() {
  train_single.object_type_u8 = 1;
  train_double.object_type_u8 = 2;
  train_triple.object_type_u8 = 3;
  might.object_type_u8 = 4;
  tempus.object_type_u8 = 5;
  dog.object_type_u8 = 6;
  train_cargo.object_type_u8 = 7;

  train_single.object_weight_u8 = 40;
  train_double.object_weight_u8 = 30;
  train_triple.object_weight_u8 = 15;
  might.object_weight_u8 = 6;
  tempus.object_weight_u8 = 5;
  dog.object_weight_u8 = 2;
  train_cargo.object_weight_u8 = 2;
}

void changeWeights(){
  addWeights(train_single.object_type_u8, train_single.object_weight_u8);
  addWeights(train_double.object_type_u8, train_double.object_weight_u8);
  addWeights(train_triple.object_type_u8, train_triple.object_weight_u8);
  addWeights(might.object_type_u8, might.object_weight_u8);
  addWeights(tempus.object_type_u8, tempus.object_weight_u8);
  addWeights(dog.object_type_u8, dog.object_weight_u8);
  addWeights(train_cargo.object_type_u8, train_cargo.object_weight_u8);
}

void addWeights(uint8_t number, uint8_t weight) {
  if (current_pos_u8 < sizeof(object_values)) {
    for (uint16_t i = 0; i < weight; i++) {
      object_values[current_pos_u8] = number;
      current_pos_u8++;
    }
  } else {
    current_pos_u8 = 0;
  }
}

/*!
 * @brief Spawn a train just above the screen in the given lane
 */
bool train_spawn(uint8_t lane_u8, train_type_t type)
{
    bool b_spawned = false;
    bool b_lane_free = true;

    if ((lane_u8 < LANE_COUNT) &&
        (type >= TRAIN_SINGLE) && (type <= TRAIN_TRIPLE))
    {
        // Don't spawn into a lane that still has a train near the top
        for (uint8_t i = 0; i < TRAIN_MAX_COUNT; i++)
        {
            if (trains[i].b_active && (trains[i].lane_u8 == lane_u8) &&
                (trains[i].pos_y_u16 < TRAIN_SPAWN_MARGIN))
            {
                b_lane_free = false;
            }
        }

        if (b_lane_free)
        {
            // Use the first free slot, the spawn point is just above screen
            for (uint8_t i = 0; (i < TRAIN_MAX_COUNT) && !b_spawned; i++)
            {
                if (!trains[i].b_active)
                {
                    trains[i].b_active = true;
                    trains[i].lane_u8 = lane_u8;
                    trains[i].type = type;
                    trains[i].pos_y_u16 = -train_total_height(type);
                    trains[i].drawn_y_i16 = trains[i].pos_y_u16;
                    b_spawned = true;
                }
            }
        }
    }

    return b_spawned;
}

/*!
 * @brief Move all active trains one step down, does not draw
 */
void train_update(void)
{
    for (uint8_t i = 0; i < TRAIN_MAX_COUNT; i++)
    {
        if (trains[i].b_active)
        {
            trains[i].pos_y_u16 += TRAIN_STEP;
        }
    }
}

/*!
 * @brief Redraw all trains that moved and remove trains that left the screen
 */
void train_draw_all(void)
{
    for (uint8_t i = 0; i < TRAIN_MAX_COUNT; i++)
    {
        train_t *p_train = &trains[i];

        if (!p_train->b_active)
        {
            continue;
        }

        if (p_train->pos_y_u16 >= (int16_t)LCD_X_MAX)
        {
            train_remove(p_train, p_train->drawn_y_i16);
            p_train->b_active = false;
        }
        else if (p_train->pos_y_u16 != p_train->drawn_y_i16)
        {
            train_draw(p_train, p_train->drawn_y_i16);
            p_train->drawn_y_i16 = p_train->pos_y_u16;
        }
    }
}

/*!
 * @brief Spawn trains in Jake's lane with the nunchuk buttons (C: single,
 *        Z: double).
 *
 * @note TEMPORARY. Will be removed once placing trains via IR works.
 */
void train_check_nunchuk_input(void)
{
    static bool b_last_c_button_state = false;
    static bool b_last_z_button_state = false;

    const bool b_c_button_state = nunchuk_is_c_button_pressed();
    const bool b_z_button_state = nunchuk_is_z_button_pressed();

    if (b_c_button_state && !b_last_c_button_state)
    {
        train_spawn((uint8_t)jake_get_position(), TRAIN_SINGLE);
    }

    if (b_z_button_state && !b_last_z_button_state)
    {
        train_spawn((uint8_t)jake_get_position(), TRAIN_DOUBLE);
    }

    b_last_c_button_state = b_c_button_state;
    b_last_z_button_state = b_z_button_state;
}

/*!
 * @brief Check whether any train in a lane overlaps Jake's hitbox
 */
bool train_check_collision(uint8_t lane_u8)
{
    bool b_collision = false;

    for (uint8_t i = 0; i < TRAIN_MAX_COUNT; i++)
    {
        if (trains[i].b_active && trains[i].lane_u8 == lane_u8)
        {
            int16_t train_top_i16 = trains[i].pos_y_u16;
            int16_t train_bottom_i16 = train_top_i16 + train_total_height(trains[i].type);

            if (train_bottom_i16 >= JAKE_HITBOX_TOP && train_top_i16 <= JAKE_HITBOX_BOTTOM)
            {
                b_collision = true;
            }
        }
    }

    return b_collision;
}

/*!
 * @brief Total height in pixels of a train, including connectors
 */
uint16_t train_total_height(train_type_t type)
{
    return ((int16_t)type * TRAIN_HEIGHT) + (((int16_t)type - 1) * TRAIN_SPACING);
}

/*!
 * @brief Redraw a train that moved down since the last frame, only the
 *        pixels that change are erased or drawn. The distance moved must be
 *        smaller than TRAIN_HEIGHT
 */
void train_draw(const train_t *p_train, int16_t old_y_i16)
{
    const int16_t left_x_u16 = lane_x_positions_u16[p_train->lane_u8] - (TRAIN_WIDTH / 2);
    const int16_t right_x_u16 = left_x_u16 + TRAIN_WIDTH - 1;
    const int16_t new_y_u16 = p_train->pos_y_u16;
    const int16_t moved_i16 = new_y_u16 - old_y_i16;
    const int16_t connecter_left_x_u16 = lane_x_positions_u16[p_train->lane_u8] - (TRAIN_CONNECTOR_WIDTH / 2);
    const int16_t connecter_right_x_u16 = connecter_left_x_u16 + TRAIN_CONNECTOR_WIDTH - 1;

    // Erase old train positions
    for (uint8_t cabin_u8 = 0; cabin_u8 < (uint8_t)p_train->type; cabin_u8++)
    {
        const int16_t old_cabin_y = old_y_i16 + cabin_u8 * (TRAIN_HEIGHT + TRAIN_SPACING);

        // Erase old top & bottom horizontal lines of cabin
        display_erase_fast_h_line(left_x_u16, old_cabin_y, TRAIN_WIDTH);
        display_erase_fast_h_line(left_x_u16, old_cabin_y + TRAIN_HEIGHT - 1, TRAIN_WIDTH);

        // Erase only top segments of vertical lines of cabin
        display_erase_fast_v_line(left_x_u16, old_cabin_y + 1, moved_i16);
        display_erase_fast_v_line(right_x_u16, old_cabin_y + 1, moved_i16);

        // Erase old connector segments
        if (cabin_u8 < (uint8_t)p_train->type - 1)
        {
            int16_t old_connector_y_u16 = old_cabin_y + TRAIN_HEIGHT;

            display_erase_fast_v_line(connecter_left_x_u16, old_connector_y_u16, moved_i16);
            display_erase_fast_v_line(connecter_right_x_u16, old_connector_y_u16, moved_i16);
        }
    }

    // Draw new train positions
    for (uint8_t cabin_u8 = 0; cabin_u8 < (uint8_t)p_train->type; cabin_u8++)
    {
        const int16_t old_cabin_y_u16 = old_y_i16 + cabin_u8 * (TRAIN_HEIGHT + TRAIN_SPACING);
        const int16_t new_cabin_y_u16 = new_y_u16 + cabin_u8 * (TRAIN_HEIGHT + TRAIN_SPACING);

        // Draw new bottom segments of vertical lines of cabin
        display_draw_fast_v_line(left_x_u16, old_cabin_y_u16 + TRAIN_HEIGHT - 1, moved_i16);
        display_draw_fast_v_line(right_x_u16, old_cabin_y_u16 + TRAIN_HEIGHT - 1, moved_i16);

        // Draw new top & bottom horizontal lines of cabin
        display_draw_fast_h_line(left_x_u16, new_cabin_y_u16, TRAIN_WIDTH);
        display_draw_fast_h_line(left_x_u16, new_cabin_y_u16 + TRAIN_HEIGHT - 1, TRAIN_WIDTH);

        // Draw new connector segments
        if (cabin_u8 < (uint8_t)p_train->type - 1)
        {
            const int16_t new_connector_y_u16 = new_cabin_y_u16 + TRAIN_HEIGHT;
            display_draw_fast_v_line(connecter_left_x_u16, new_connector_y_u16, TRAIN_SPACING);
            display_draw_fast_v_line(connecter_right_x_u16, new_connector_y_u16, TRAIN_SPACING);
        }
    }
}

/*!
 * @brief Erase a complete train from the screen
 */
void train_remove(const train_t *p_train, int16_t pos_y_i16)
{
    const int16_t left_x_u16 = lane_x_positions_u16[p_train->lane_u8] - TRAIN_WIDTH / 2;
    const int16_t right_x_u16 = left_x_u16 + TRAIN_WIDTH - 1;

    for (uint8_t cabin_u8 = 0; cabin_u8 < (uint8_t)p_train->type; cabin_u8++)
    {
        const int16_t cabin_y_u16 = pos_y_i16 + cabin_u8 * (TRAIN_HEIGHT + TRAIN_SPACING);

        // Erase top & bottom horizontal lines of cabin
        display_erase_fast_h_line(left_x_u16, cabin_y_u16, TRAIN_WIDTH);
        display_erase_fast_h_line(left_x_u16, cabin_y_u16 + TRAIN_HEIGHT - 1, TRAIN_WIDTH);

        // Erase vertical lines of cabin
        display_erase_fast_v_line(left_x_u16, cabin_y_u16 + 1, TRAIN_HEIGHT - 2);
        display_erase_fast_v_line(right_x_u16, cabin_y_u16 + 1, TRAIN_HEIGHT - 2);

        // Erase connectors
        if (cabin_u8 < (uint8_t)p_train->type - 1)
        {
            const int16_t connector_left_x_u16 = lane_x_positions_u16[p_train->lane_u8] - TRAIN_CONNECTOR_WIDTH / 2;
            const int16_t connector_right_x_u16 = connector_left_x_u16 + TRAIN_CONNECTOR_WIDTH - 1;
            const int16_t connector_y_u16 = cabin_y_u16 + TRAIN_HEIGHT;

            display_erase_fast_v_line(connector_left_x_u16, connector_y_u16, TRAIN_SPACING);
            display_erase_fast_v_line(connector_right_x_u16, connector_y_u16, TRAIN_SPACING);
        }
    }
}
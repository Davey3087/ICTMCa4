#include <Arduino.h>
#include "JakePosition.h"
#include "nunchuk.h"

#define jake_start_position 2U
#define jake_max_position 4U
#define jake_min_position 0U
#define left -1
#define right 1U

// Initialize Jake's position to the starting position
int8_t jake_position = jake_start_position;

int8_t update_jake_position()
{
    // store the previous direction to prevent Jake from moving multiple times in the same input
    static int8_t previous_direction = 0; 

    int8_t direction = nunchuk_get_x_delta();

    if (direction != 0 && previous_direction == 0)
    {
        if (direction == left && jake_position > jake_min_position)
        {
            jake_position--;
        }
        
        else if (direction == right && jake_position < jake_max_position)
        {
        jake_position++;
        }
    }

    previous_direction = direction;

    return jake_position;
}

void display_jake_position()
{
    Serial.print(F("Jake is on track: "));
    Serial.println(jake_position);
}
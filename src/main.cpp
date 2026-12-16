/**
 * @file main.cpp
 *
 * @brief Main entry point for the game.
 * 
 */

#include <Arduino.h>
#include "game.h"

int main()
{
    init();

    game_init();

    for (;;)
    {
        game_update();
    }

    return 0;
}


// Test Commit text
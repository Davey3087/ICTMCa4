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

// test commit text
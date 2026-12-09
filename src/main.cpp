#include <Arduino.h>
#include "game.h"
#include "LED.h"
#include "receiver.h"
#include "protocolHandler.h"

int main()
{
    init();

    LEDinit();

    startProtocol();

    game_init();

    for (;;)
    {
        game_update();
        sendProtocol();
    }

    return 0;
}
#include <Arduino.h>
#include "game.h"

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
#include <Arduino.h>
#include <NintendoExtensionCtrl.h>

// Init nunchuk
Nunchuk nunchuk;

void setup() 
{
    // Init nunchuk
    nunchuk.begin();

    // Wait for nunchuk to connect
    while (!nunchuk.connect()) 
    {
        delay(100);
    }
}

int main()
{
    // Init Arduino and call setup
    init();
    setup();

    for(; ;)
    {
        // Update nunchuk data
        nunchuk.update();

        // Read nunchuk data
        nunchuk.joyX();
        nunchuk.joyY();
        nunchuk.buttonZ();
        nunchuk.buttonC();

    }
}
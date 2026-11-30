#include <ArduinoNunchuk.h>

// Init nunchuk
ArduinoNunchuk nunchuk;

void setup() 
{
    nunchuk.init();
}

int main()
{
    // Init Arduino and call setup
    setup();

    for(; ;)
    {
        nunchuk.update();

        nunchuk.analogX;
        nunchuk.analogY;
        nunchuk.accelX;
        nunchuk.accelY;
        nunchuk.accelZ;
        nunchuk.zButton;
        nunchuk.cButton;

        delay(20);

    }
}
#include <Wire.h>
#include <Accessory.h>

// Init nunchuk
Accessory nunchuk;

void setup() 
{
    nunchuk.begin();
}

int main()
{
    // Init Arduino and call setup
    setup();

    for(; ;)
    {
        nunchuk.readData();

        nunchuk.getJoyX();
        nunchuk.getJoyY();
        nunchuk.getAccelX();
        nunchuk.getAccelY();
        nunchuk.getAccelZ();
        nunchuk.getButtonZ();
        nunchuk.getButtonC();

        delay(20);

    }
}
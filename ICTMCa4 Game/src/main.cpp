#include <Arduino.h>
#include <NintendoExtensionCtrl.h>

#define baudrate 115200U
#define connect_wait_time_ms 1000U
#define update_wait_time_ms 100U

// Init nunchuk
Nunchuk nunchuk;

void setup() 
{
    // Init serial and nunchuk
    Serial.begin(baudrate);
    nunchuk.begin();

    // Wait for nunchuk to connect
    while(!nunchuk.connect())
    {
        Serial.println("Nunchuk not found. Retrying...");
        delay(connect_wait_time_ms);
    }
    Serial.println("Nunchuk connected.");
}

int main()
{
    // Init Arduino and call setup
    init();
    setup();

    for(; ;)
    {
        // update nunchuk data
        nunchuk.update();

        // Print nunchuk data to serial monitor
        Serial.print("JoyX: ");
        Serial.println(nunchuk.joyX());
        Serial.print("JoyY: ");
        Serial.println(nunchuk.joyY());
        Serial.print("ButtonZ: ");
        Serial.println(nunchuk.buttonZ());
        Serial.print("ButtonC: ");
        Serial.println(nunchuk.buttonC());

        delay(update_wait_time_ms);

    }
}
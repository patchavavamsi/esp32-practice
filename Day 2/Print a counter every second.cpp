
#include <Arduino.h>

unsigned int counter = 0;

void setup()
{
    Serial.begin(115200);

    Serial.println("ESP32 UART Communication");
}

void loop()
{
    counter++;

    Serial.print("Counter: ");
    Serial.println(counter);

    delay(1000);
}

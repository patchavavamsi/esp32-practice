
#include <Arduino.h>
#include <Wire.h>

void setup()
{
    Serial.begin(115200);

    // Initialize I2C communication
    Wire.begin(21, 22);

    Serial.println();
    Serial.println("===== I2C SCANNER =====");
    Serial.println("Scanning I2C devices...");
}

void loop()
{
    byte error;
    int devices = 0;

    Serial.println();
    Serial.println("Scanning...");

    for (byte address = 1; address < 127; address++)
    {
        Wire.beginTransmission(address);

        error = Wire.endTransmission();

        if (error == 0)
        {
            Serial.print("I2C device found at address: 0x");

            if (address < 16)
                Serial.print("0");

            Serial.println(address, HEX);

            devices++;
        }
    }

    if (devices == 0)
    {
        Serial.println("No I2C devices found!");
    }
    else
    {
        Serial.print("Total devices found: ");
        Serial.println(devices);
    }

    delay(3000);
}

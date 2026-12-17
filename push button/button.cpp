
#include <Arduino.h>

#define BUTTON_PIN 27

void setup()
{
    Serial.begin(115200);

    // Enable internal pull-up resistor
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    Serial.println("ESP32 Button Reading");
}

void loop()
{
    int buttonState = digitalRead(BUTTON_PIN);

    if (buttonState == LOW)
    {
        Serial.println("Button Pressed");
    }
    else
    {
        Serial.println("Button Released");
    }

    delay(500);
}

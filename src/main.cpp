
#include <Arduino.h>

#define LED_PIN 2

unsigned long previousMillis = 0;

const unsigned long interval = 1000;

int ledState = LOW;

void setup()
{
    pinMode(LED_PIN, OUTPUT);
}

void loop()
{
    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= interval)
    {
        previousMillis = currentMillis;

        ledState = !ledState;

        digitalWrite(LED_PIN, ledState);
    }
}

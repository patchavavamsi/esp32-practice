
#include <Arduino.h>

#define LED_PIN 2
#define BUTTON_PIN 4

unsigned long previousMillis = 0;
const unsigned long interval = 1000;
int ledState = LOW;

int lastButtonState = HIGH;
int stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

int buttonPressCount = 0;

void setup()
{
    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    Serial.println("ESP32 GPIO Program Started");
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

    int reading = digitalRead(BUTTON_PIN);

    if (reading != lastButtonState)
    {
        lastDebounceTime = millis();
    }

    if (millis() - lastDebounceTime > debounceDelay)
    {
        if (reading != stableButtonState)
        {
            stableButtonState = reading;

            if (stableButtonState == LOW)
            {
                buttonPressCount++;

                Serial.print("Button Press Count: ");
                Serial.println(buttonPressCount);
            }
        }
    }

    lastButtonState = reading;
}

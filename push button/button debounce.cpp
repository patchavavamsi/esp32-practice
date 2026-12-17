
#include <Arduino.h>

#define BUTTON_PIN 27

const unsigned long debounceDelay = 50;

int lastButtonReading = HIGH;
int stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;

unsigned int pressCount = 0;

void setup()
{
    Serial.begin(115200);

    pinMode(BUTTON_PIN, INPUT_PULLUP);

    Serial.println("ESP32 Button Debouncing");
    Serial.println("Press the button...");
}

void loop()
{
    // Read the button
    int reading = digitalRead(BUTTON_PIN);

    // Detect a change in the reading
    if (reading != lastButtonReading)
    {
        lastDebounceTime = millis();
    }

    // Wait until the reading is stable
    if (millis() - lastDebounceTime >= debounceDelay)
    {
        // Check whether the stable state changed
        if (reading != stableButtonState)
        {
            stableButtonState = reading;

            // Count only when the button is pressed
            if (stableButtonState == LOW)
            {
                pressCount++;

                Serial.print("Button Press Count: ");
                Serial.println(pressCount);
            }
        }
    }

    lastButtonReading = reading;
}

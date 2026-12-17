
#include <Arduino.h>
#include <string.h>

#define LED_PIN 25

bool ledState = false;

void led_on()
{
    digitalWrite(LED_PIN, HIGH);
    ledState = true;
    Serial.println("LED is ON");
}

void led_off()
{
    digitalWrite(LED_PIN, LOW);
    ledState = false;
    Serial.println("LED is OFF");
}

void status()
{
    if (ledState)
        Serial.println("LED Status: ON");
    else
        Serial.println("LED Status: OFF");
}

struct Command
{
    const char *name;
    void (*function)();
};

Command commands[] =
{
    {"led_on", led_on},
    {"led_off", led_off},
    {"status", status}
};

const int commandCount = sizeof(commands) / sizeof(commands[0]);

char inputBuffer[50];
int inputIndex = 0;

void setup()
{
    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    Serial.println("ESP32 Command Handler");
    Serial.println("Commands: led_on, led_off, status");
}

void loop()
{
    while (Serial.available() > 0)
    {
        char receivedChar = Serial.read();

        if (receivedChar == '\n' || receivedChar == '\r')
        {
            if (inputIndex > 0)
            {
                inputBuffer[inputIndex] = '\0';

                bool found = false;

                for (int i = 0; i < commandCount; i++)
                {
                    if (strcmp(inputBuffer, commands[i].name) == 0)
                    {
                        commands[i].function();
                        found = true;
                        break;
                    }
                }

                if (!found)
                    Serial.println("Unknown command");

                inputIndex = 0;
            }
        }
        else if (inputIndex < sizeof(inputBuffer) - 1)
        {
            inputBuffer[inputIndex++] = receivedChar;
        }
        else
        {
            inputIndex = 0;
            Serial.println("Command too long");
        }
    }
}

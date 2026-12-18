#include <Arduino.h>
#include <stdlib.h>

void setup()
{
    pinMode(LED_BUILTIN, OUTPUT);
    Serial.begin(9600);

    srand(analogRead(A0));

    Serial.println("Wpisz 1 tak szybko jak zobaczysz diode");
}

void loop()
{
    int dice = (rand() % 4 + 1) * 1000;
    delay(dice);
    while (Serial.read() >= 0)
        ;

    digitalWrite(LED_BUILTIN, HIGH);

    unsigned long time_elapsed = millis();

    while (true)
    {

        if (Serial.available())
        {
            char znak = Serial.read();

            if (znak == '1')
            {
                unsigned long reaction = millis() - time_elapsed;
                Serial.println("Dioda wlaczona");
                Serial.println(dice);
                Serial.println("time elapsed");
                Serial.println(reaction);
                digitalWrite(LED_BUILTIN, LOW);
                Serial.println("Dioda wylaczona");
                break;
            }
        }
    }
}
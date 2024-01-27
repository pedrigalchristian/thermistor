#include <Arduino.h>
#include <string>

#define print(str, var, dlim) \
    Serial.print(str); \
    Serial.print(var); \
    Serial.print(dlim)

String readFromKeyboard();

uint16_t prev_time, curr_time = 0;
uint16_t pollTime = 1000; // milliseconds

void setup()
{
    Serial.begin(115200);
    
}

void loop()
{
    curr_time = millis();
    if ( curr_time - prev_time >=  pollTime )
    {
        print("Heartbeat: ", curr_time / 1000,  " seconds\n");
    }

    
    String output = readFromKeyboard();
    if ( output != 0 )
    {
        Serial.println(output);
    }

    
}

String readFromKeyboard()
{
    String input = Serial.readStringUntil('\n');

    return input;

};

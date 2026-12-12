/**
 * @file main-input.cpp
 * @brief Serial echo test (PlatformIO env: input).
 *
 * Echoes each line typed into the serial monitor and prints a heartbeat
 * with the uptime in seconds.
 *
 * @author Christian Pedrigal
 */
#include <Arduino.h>
#include <string>

/// Print a label, a value, and a delimiter on one Serial line.
#define print(str, var, dlim) \
    Serial.print(str); \
    Serial.print(var); \
    Serial.print(dlim)

String readFromKeyboard();

uint16_t prev_time, curr_time = 0;
uint16_t pollTime = 1000; // milliseconds

/** @brief Open Serial at 115200 baud. */
void setup()
{
    Serial.begin(115200);
    
}

/** @brief Print the heartbeat and echo any line received. */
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

/**
 * @brief Read one line from Serial (blocks until newline or timeout).
 * @return The line without its newline, or an empty String on timeout.
 */
String readFromKeyboard()
{
    String input = Serial.readStringUntil('\n');

    return input;

};

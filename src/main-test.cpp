/**
 * @file main-test.cpp
 * @brief Potentiometer-to-PWM test (PlatformIO env: test).
 *
 * Reads a potentiometer on A0, scales it to 0-255, and writes it as PWM on
 * pin 3, printing the value. Used to check a fan or motor driver by hand.
 *
 * @author Christian Pedrigal
 */
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_MPU6050.h>
#include <LiquidCrystal_I2C.h>

#define POT_READ 0
#define PMW_OUT 3
#define LOOP_DELAY 75
#define ANALOG_MIN 0.0
#define PWM_MIN 0.0
#define ANALOG_MAX 1023.0
#define PWM_MAX 255.0

/// Print a label, a value, and a delimiter on one Serial line.
#define printt(str, var, dlim) \
    Serial.print(str); \
    Serial.print(var); \
    Serial.print(dlim)

float reading, output;

/** @brief Set the PWM pin as an output and open Serial. */
void setup() {
    pinMode(PMW_OUT, OUTPUT);
    Serial.begin(9600);
}

/** @brief Read the pot, map it to PWM, print it, and write it out. */
void loop() {

    reading = map(analogRead(POT_READ), ANALOG_MIN, ANALOG_MAX, PWM_MIN, PWM_MAX);

    printt("PWM Out: ", reading, "\n");


    analogWrite(PMW_OUT, reading);


    delay(LOOP_DELAY);

}

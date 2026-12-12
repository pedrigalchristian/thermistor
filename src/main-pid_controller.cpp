/**
 * @file main-pid_controller.cpp
 * @brief Early temperature PID loop prototype (PlatformIO env: pid_controller).
 *
 * Reads an analog temperature input, computes a PID output against a 20 C
 * setpoint, and drives a PWM pin with a software duty cycle.
 *
 * @note Exploratory code: the custom map() ignores its offsets and the duty
 *       cycle is not yet applied correctly. The finished control loop is in
 *       main-finalproj.cpp.
 *
 * @author Christian Pedrigal
 */
#include <Arduino.h>

/// Print a label, a value, and a delimiter on one Serial line.
#define print(str, var, dlim) \
    Serial.print(str); \
    Serial.print(var); \
    Serial.print(dlim)

// PID gains
float Kp = 3.0;
float Ki = 0.0;
float Kd = 0.0;
uint16_t baud_rate = 9600;

uint8_t pwmPin = 10;

static const uint8_t PWM_MIN = 0; 
static const uint8_t ANALOG_MIN = 0;
static const uint16_t PWM_MAX = pow(2, 8) - 1;
static const uint16_t ANALOG_MAX = pow(2, 10) - 1;

// Calculations for error
int32_t prev_error = 0;
uint32_t integral = 0;
uint32_t derivative = 0;

float setpoint = 20.f; // C
float reading;
float error;
float output; 

// Polling method
uint16_t prev_time = 0;
uint16_t curr_time = millis();

// PWM parameters
float duty_cycle_percent;
uint16_t period_seconds = 20;

// Function declarations
long map(long, long, long, long, long);

/** @brief Open Serial. */
void setup()
{
    Serial.begin(baud_rate);
    
}

/** @brief Read the input, compute the PID output, and update the PWM pin. */
void loop()
{
    reading = map(analogRead(pwmPin), ANALOG_MIN, ANALOG_MAX, PWM_MIN, PWM_MAX);
    
    error = setpoint - reading;

    integral += error;
    derivative = error - prev_error;
    output = (Kp * error) + (Ki * integral) + (Kd * derivative);

    duty_cycle_percent = (output * PWM_MAX) / PWM_MAX;

   constrain(duty_cycle_percent, 0, 100);

    // Polling method
    if ( ( curr_time - prev_time ) >= period_seconds*duty_cycle_percent )
    {
        analogWrite(pwmPin, HIGH);

        prev_time = curr_time;
    }    

    curr_time = millis() * 1000;



}


/**
 * @brief Linear scale of `i` by the ratio of the output and input spans.
 * @note Offsets are not applied, so this differs from Arduino's map().
 */
long map(long i, long x_i, long x_o, long y_i, long y_o)
{
    return ((((float)y_o - (float)y_i)/((float)x_o - (float)x_i)) * (float)i);
}

/**
 * @brief Convert a TMP36-style sensor voltage to temperature.
 * @param voltage Sensor output in volts
 */
float mapVoltageToTemp(float voltage)
{
    return (voltage - 0.5) / 100;
}

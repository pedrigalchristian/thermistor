#include <cstdint>

float Kp = 0.0;
float Ki = 0.0;
float Kd = 0.0;
uint16_t baud_rate = 9600;

int32_t prev_error = 0;
uint32_t integral = 0;

int32_t setpoint;
int32_t value;
int32_t error;

void setup()
{
    Serial.begin(baud_rate);
    
}

void loop()
{
    setpoint = analogRead();
}
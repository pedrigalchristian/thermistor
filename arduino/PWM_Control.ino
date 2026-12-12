/**
 * @file PWM_Control.ino
 * @brief Proportional temperature control of a heater with slow software PWM.
 *
 * Reads a TMP36 sensor and, when the mode switch is HIGH, sets a duty cycle
 * of Kp * (setpoint - temperature), clamped to 0-100 %. The heater pin is
 * toggled over a 20 s period to apply that duty cycle without blocking. The
 * LCD and serial monitor show the setpoint, temperature, duty cycle, and
 * mode. Manual mode is not implemented yet.
 */
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

// Initialize the LCD
LiquidCrystal_I2C lcd(0x27, 20, 4);

// TMP36 Pin Variables
int sensorPin = 2;
int pwmPin = 13;  // PWM output pin
int controlSwitchPin = 10; // Pin connected to the switch
float setPoint = 30.0;  // Desired temperature in degrees Celsius

// Proportional Control Variables
float Kp = 30.0;  // Proportional gain, adjust this for tuning

// PWM Configuration
const long pwmPeriod = 20000; // PWM period in milliseconds (5 seconds)
unsigned long lastPwmToggle = 0;
bool pwmState = LOW;

// Update Interval
const long updateInterval = 667;  // Update interval in milliseconds
unsigned long lastUpdateTime = 0;

/** @brief Start Serial and the LCD, and set the heater and switch pins. */
void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  pinMode(pwmPin, OUTPUT);  // Set PWM pin as output
  pinMode(controlSwitchPin, INPUT); // Set control switch pin as input
}

/**
 * @brief Every 667 ms read the temperature, update the duty cycle and
 *        displays, and toggle the heater pin to match the duty cycle.
 */
void loop() {
  unsigned long currentMillis = millis();

  // Reading temperature and calculating PWM duty cycle
  if (currentMillis - lastUpdateTime > updateInterval) {
    lastUpdateTime = currentMillis;
    float reading = analogRead(sensorPin);
    float voltage = reading * 5.0 / 1024.0;
    float temperatureC = (voltage - 0.5) * 100;
    int pwmDutyCycle = 0;

    if (digitalRead(controlSwitchPin) == HIGH) {
      // Software Control
      float error = setPoint - temperatureC;
      pwmDutyCycle = Kp * error;
      pwmDutyCycle = constrain(pwmDutyCycle, 0, 100);  // Ensure duty cycle is within 0-100%
    } else {
      // Manual Control (existing logic)
      // Implement existing manual control logic here
    }

    // Displaying values on LCD
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Set: "); lcd.print(setPoint); lcd.print(" C");
    lcd.setCursor(0, 1);
    lcd.print("Current: "); lcd.print(temperatureC); lcd.print(" C");
    lcd.setCursor(0, 2);
    lcd.print("PWM Duty Cycle: "); lcd.print(pwmDutyCycle);
    lcd.setCursor(0, 3);
    lcd.print(digitalRead(controlSwitchPin) == HIGH ? "Mode: Sensor" : "Mode: Manual");

    // Serial Monitor Output
 Serial.print(setPoint); Serial.println(" C");
Serial.print(temperatureC); Serial.println(" degrees C");
Serial.println(pwmDutyCycle);
    Serial.println(digitalRead(controlSwitchPin) == HIGH ? "Mode: Sensor" : "Mode: Manual");

  // PWM Control without delay
  if (pwmDutyCycle < 100) { // Check if PWM is not 100%
    if (currentMillis - lastPwmToggle > (pwmState == HIGH ? pwmDutyCycle * (pwmPeriod / 100) : pwmPeriod - pwmDutyCycle * (pwmPeriod / 100))) {
      pwmState = !pwmState;  // Toggle PWM state
      digitalWrite(pwmPin, pwmState);
      lastPwmToggle = currentMillis;
    }
  } else {
    digitalWrite(pwmPin, HIGH); // Keep PWM HIGH if duty cycle is 100%
  }
}
}

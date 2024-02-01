#include <LiquidCrystal_I2C.h>
#include <Wire.h>

// Initialize the LCD
LiquidCrystal_I2C lcd(0x27, 20, 4);

// TMP36 Pin Variables
const int sensorPin = 2;
const int pwmPin = 13;  // PWM output pin
const int controlSwitchPin = 10; // Pin connected to the switch
const float setPoint = 30.0;  // Desired temperature in degrees Celsius

// PID Control Variables
const float Kp = 25.0;  // Proportional gain
const float Ki = 0.00;   // Integral gain
const float Kd = 0.0;   // Derivative gain

float previous_error = 0.0; // For storing the previous error
float integral = 0.0;       // Integral term

// PWM Configuration
const long pwmPeriod = 5000; // PWM period in milliseconds (5 seconds)
unsigned long lastPwmToggle = 0;
bool pwmState = LOW;

// Data Smoothing
const int numReadings = 10;
float readings[numReadings];  // Temperature readings from the sensor
int readIndex = 0;  // Index of the current reading
float total = 0;  // The running total
float average = 0;  // The average

// Display Update Control
int displayUpdateCounter = 0; // Counter to control display update frequency

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  pinMode(pwmPin, OUTPUT);  // Set PWM pin as output
  pinMode(controlSwitchPin, INPUT); // Set control switch pin as input

  // Initialize all the readings to 0
  for (int thisReading = 0; thisReading < numReadings; thisReading++) {
    readings[thisReading] = 0;
  }
}

void loop() {
  delay(250);  // Delay for 250ms in each loop iteration

  // Subtract the last reading:
  total = total - readings[readIndex];
  // Read temperature and store in the circular array
  readings[readIndex] = readTemperature();
  // Add the reading to the total
  total = total + readings[readIndex];
  // Advance to the next position in the array
  readIndex = readIndex + 1;

  // If we're at the end of the array, wrap around to the beginning
  if (readIndex >= numReadings) {
    readIndex = 0;
  }

  // Calculate the average
  average = total / numReadings;

  // Increment display update counter
  displayUpdateCounter++;
  // Update display every 10th reading
  if (displayUpdateCounter >= 10) {
    int pwmDutyCycle = calculatePwmDutyCycle(average);
    displayValues(average, pwmDutyCycle);
    displayUpdateCounter = 0; // Reset the counter


//Also only output serial every 10 cycles 
outputSerial(average, calculatePwmDutyCycle(average));


  }
// Moved outside the loop
 if (digitalRead(controlSwitchPin) == HIGH) {
    controlPwm(calculatePwmDutyCycle(average), millis());
  } else {
  
  }
  
}

float readTemperature() {
  float reading = analogRead(sensorPin);
  float voltage = reading * 5.0 / 1024.0;
  return (voltage - 0.5) * 100;
}

int calculatePwmDutyCycle(float temperatureC) {
  float error = setPoint - temperatureC;
  integral += error;  // Accumulate the integral
  float derivative = error - previous_error; // Calculate the derivative

  int pwmDutyCycle = Kp * error + Ki * integral + Kd * derivative; // PID formula
  pwmDutyCycle = pwmDutyCycle+50; //Feedforwards control 
  pwmDutyCycle = constrain(pwmDutyCycle, 0, 100); // Constrain the value between 0 and 100

  previous_error = error; // Store current error for next cycle

  return pwmDutyCycle;
  //return 75; //Quick and dirty feedforward control 
}

void displayValues(float temperatureC, int pwmDutyCycle) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Set: "); lcd.print(setPoint); lcd.print(" C");
  lcd.setCursor(0, 1);
  lcd.print("Current: "); lcd.print(temperatureC); lcd.print(" C");
  lcd.setCursor(0, 2);
  lcd.print("PWM Duty Cycle: "); lcd.print(pwmDutyCycle);
  lcd.setCursor(0, 3);
  lcd.print(digitalRead(controlSwitchPin) == HIGH ? "Mode: Sensor" : "Mode: Manual");
}

void outputSerial(float temperatureC, int pwmDutyCycle) {
  Serial.print(setPoint);
  Serial.println(" C Set");
  Serial.print(temperatureC);
  Serial.println(" degrees C Current");
  Serial.print(pwmDutyCycle);
  Serial.println(" PWM Duty Cycle");
  Serial.println(digitalRead(controlSwitchPin) == HIGH ? "Sensor Mode" : "Manual Mode");
  Serial.print(Kp * (setPoint - temperatureC));
  Serial.println(" P Term");
  Serial.print(Ki * integral);
  Serial.println(" I Term");
  Serial.print(Kd * (setPoint - temperatureC - previous_error));
  Serial.println(" D Term");
}

void controlPwm(int pwmDutyCycle, unsigned long currentMillis) {
  if (pwmDutyCycle < 100) {
    if (currentMillis - lastPwmToggle > (pwmState == HIGH ? pwmDutyCycle * (pwmPeriod / 100) : pwmPeriod - pwmDutyCycle * (pwmPeriod / 100))) {
      pwmState = !pwmState;
      digitalWrite(pwmPin, pwmState);
      lastPwmToggle = currentMillis;
    }
  } else {
    digitalWrite(pwmPin, HIGH);
  }
}

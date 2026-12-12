/**
 * @file main-finalproj.cpp
 * @brief Two-fan beam balancer with a tunable PID controller
 *        (PlatformIO env: finalproj, Arduino Mega).
 *
 * A beam pivots in the middle with a fan at each end. An MPU6050 measures
 * the beam angle, and a PID controller drives the fans differentially to
 * hold the angle set on a potentiometer. Each PID term can be switched on
 * or off and tuned live with its own potentiometer; the LCD shows the angle,
 * gains, fan speeds, and controller output.
 *
 * @author Christian Pedrigal
 */
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_MPU6050.h>
#include <LiquidCrystal_I2C.h>

// Sensor and actuator pins
#define L_FAN_PIN 12   // Left fan PWM pin
#define R_FAN_PIN 10   // Right fan PWM pin

// BOUNDS
#define PWM_MAX 235
#define PWM_SOFT_MIN 50
#define PWM_MIN 0
#define RPM_MIN 0
#define RPM_MAX 5300
#define ANALOG_MAX 1023.0
#define ANALOG_MIN 0.0
#define MAX_ANGLE 15.0
#define MIN_ANGLE -15.0

// User Interface Pins
#define POT1_PIN A2    // P-term potentiometer
#define POT2_PIN A3    // I-term potentiometer
#define POT3_PIN A0    // D-term potentiometer
#define POT4_PIN A1    // Desired position potentiometer
#define SW1_PIN 50     // P-term toggle switch
#define SW2_PIN 51     // I-term toggle switch
#define SW3_PIN 52     // D-term toggle switch
#define SW4_PIN 53     // Desired position vs. GO_HOME toggle switch

/// Print a label, a value, and a delimiter on one Serial line.
#define printt(str, var, dlim) \
    Serial.print(str); \
    Serial.print(var); \
    Serial.print(dlim)
;

// Setpoint-change detection and moving-average window
#define ANGLE_RESOLUTION_DIGITS 3
#define ANGLE_RESOLUTION_TOLERANCE 2
#define CIRCULAR_ARRAY_SIZE 5

Adafruit_MPU6050 mpu;
LiquidCrystal_I2C lcd(0x27, 20, 4); // Set the LCD I2C address

// Maximum PID term values
const double max_P = 200.0, max_I = 50.0, max_D = 200.0;

// Global variables for PID control
double lastError = 0.0; // Last angle error
double integral = 0.0; // Integral of error
double P_term = 0.0, I_term = 0.0, D_term = 0.0; // PID terms
bool useP = false, useI = false, useD = false; // Flags for PID usage

int pwmValueL, pwmValueR = 0; // PWMValues for Left and Right Fan

double currentAngle;
double desiredAngle;
double sampleAngle;
double error;
double pidOut;
int pwmOut;
int pidOutput;
int commandedRPML;
int commandedRPMR;
double lastDesiredAngle;
double minPidOutput = 0;
double maxPidOutput = 0;
float output[2];
float movingAverage[CIRCULAR_ARRAY_SIZE] = {0};
int idx = 0;

bool hasDesiredAngleChanged;

/** @brief Read the P, I, and D toggle switches into useP/useI/useD. */
void checkPIDSettings() {
  useP = digitalRead(SW1_PIN) == HIGH;
  useI = digitalRead(SW2_PIN) == HIGH;
  useD = digitalRead(SW3_PIN) == HIGH;
}

/** @brief Scale the three gain potentiometers onto 0..max_P, max_I, max_D. */
void updatePIDTerms() {
  P_term = analogRead(POT1_PIN) / ANALOG_MAX * max_P;
  I_term = analogRead(POT2_PIN) / ANALOG_MAX * max_I;
  D_term = analogRead(POT3_PIN) / ANALOG_MAX * max_D;
}

/** @brief Beam angle in degrees from the accelerometer (atan2 of y and z). */
double getCurrentAngle() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  return atan2(a.acceleration.y, a.acceleration.z) * 180 / PI;
}

/**
 * @brief Target angle in degrees.
 * @return 0 when the home switch is on, otherwise the setpoint potentiometer
 *         mapped onto the allowed angle range.
 */
double getDesiredAngle() {
  if (digitalRead(SW4_PIN) == HIGH) {
    return 0; // The MPU knows what 0 angle is without intervention
  } else {
    return map((float)analogRead(POT4_PIN), ANALOG_MIN, ANALOG_MAX, MIN_ANGLE, MAX_ANGLE);
  }
}

/**
 * @brief One PID step using whichever terms are enabled.
 * @param error Desired minus current angle (degrees)
 * @param flushWindup If true, reset the integral (used when the setpoint changes)
 * @return Controller output
 */
double controlAngle(double error, bool flushWindup) {
  if (useI) {
    integral += error;
  } else {
    integral = 0;
  }
  
  if (flushWindup) { integral = 0; Serial.println("\n\nFlushed Windup!\n\n");}
  
  double derivative = error - lastError;
  double pidOutput = 0;
  if (useP) pidOutput += P_term * error;
  if (useI) pidOutput += I_term * integral;
  if (useD) pidOutput += D_term * derivative;
  
  lastError = error;

  return pidOutput;
}

/** @brief Clamp the PID output to +/-PWM_MAX. */
int calculatePWM(double pidOutput) {
  // Ensure PWM value is within 0-255 range
  return constrain((int)(pidOutput), -PWM_MAX, PWM_MAX); // TODO: Change 200 to values
}

/**
 * @brief Split a signed PWM command between the two fans around a base speed.
 * @param output Two-element array that receives {right, left} PWM
 * @param pwmOutput Signed command from calculatePWM()
 * @param basePwm Speed both fans run at when the command is 0
 * @return `output`, each value clamped to PWM_SOFT_MIN..PWM_MAX
 */
float* calculateDifferentialPWM(float output[], double pwmOutput, float basePwm) {
    // float* output = (float*)malloc(sizeof(float) * 2); // Dynamically allocate array of 2 integers
    
    output[0] = basePwm + pwmOutput/2;
    output[1] = basePwm - pwmOutput/2;

    output[0] = constrain(int(output[0]), PWM_SOFT_MIN, PWM_MAX);
    output[1] = constrain(int(output[1]), PWM_SOFT_MIN, PWM_MAX);

    return output;
}

/**
 * @brief Store `val` at `idx` in a circular buffer and return the buffer mean.
 */
float getMovingAverage(float array[], int idx, float val, int arrSize) {
  
  array[idx] = val;
  float sum = 0;
  for ( int i = 0; i < arrSize; i++ ) sum += array[i];
  return sum / arrSize;
}

/** @brief Show angle, setpoint, active gains, fan RPM, and PID output on the 20x4 LCD. */
void updateLCD(double currentAngle, double desiredAngle, double pidOutput, int commandedRPML, int commandedRPMR) {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("A: ");
  lcd.print(currentAngle);
  lcd.print(" D: ");
  lcd.print(desiredAngle);

  lcd.setCursor(0, 1);
  String controlModes = "";
  if (useP) controlModes += "P";
  if (useI) controlModes += "I";
  if (useD) controlModes += "D";
  controlModes += ": ";
  if (useP) controlModes += String(P_term, 1);
  if (useI) controlModes += "/" + String(I_term, 1);
  if (useD) controlModes += "/" + String(D_term, 1);
  lcd.print(controlModes);

  lcd.setCursor(0, 2);
  lcd.print("L:");
  lcd.print(commandedRPML);
  lcd.print(" R:");
  lcd.print(commandedRPMR);

  lcd.setCursor(0, 3);
  lcd.print("PID Out:");
  lcd.print(pidOutput, 1);
}

/** @brief Start Serial, configure the MPU6050 and LCD. */
void setup() {
  Serial.begin(9600);
  pinMode(L_FAN_PIN, OUTPUT);
  pinMode(R_FAN_PIN, OUTPUT);

  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) delay(10);
  }
  
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  Serial.println("MPU6050 Found!");

  lcd.init();
  lcd.backlight();
}

/**
 * @brief Control loop (about 10 Hz): read inputs, run the PID, drive the
 *        fans, and refresh the LCD.
 */
void loop() {

  idx = idx % CIRCULAR_ARRAY_SIZE;
  //printt("Index: ", idx, "\t");


  checkPIDSettings();
  updatePIDTerms();
  sampleAngle = getCurrentAngle();
  currentAngle = getMovingAverage(movingAverage, idx, sampleAngle, CIRCULAR_ARRAY_SIZE);

  // for (int i = 0; i < CIRCULAR_ARRAY_SIZE; i++)
  // {
  //   Serial.print(i);
  //   printt(": ", movingAverage[i], ", ");
  // }
  // Serial.println("\n\n");
  desiredAngle = getDesiredAngle();
  printt("Desired Angle: ", desiredAngle, "\t");
  error = desiredAngle - currentAngle;

  printt("Sample Angle: ", sampleAngle, "\t");
  printt("Current Angle: ", currentAngle, "\t");

  printt("Error: ", error, "\t");
  // printt("Same Setpoint?: ", desiredAngle == lastDesiredAngle, "\t");
  //printt("Desired - lastDesired: ", (desiredAngle - lastDesiredAngle)*ANGLE_RESOLUTION_DIGITS, "\t");

  // Check if Desired Angle 
  hasDesiredAngleChanged = (abs((desiredAngle - lastDesiredAngle)*ANGLE_RESOLUTION_DIGITS) > ANGLE_RESOLUTION_TOLERANCE);

  // Update PID output based on current control settings
  pidOutput = controlAngle(error, hasDesiredAngleChanged);
  if (pidOutput > maxPidOutput) maxPidOutput = pidOutput;
  if (pidOutput < minPidOutput) minPidOutput = pidOutput;

  
  printt("pidOutput: ", pidOutput, "\t");

  // printt("maxPidOutout: ", maxPidOutput, "\t");
  // printt("minPidOutput: ", minPidOutput, "\t");

  // Determine fan activation based on PID output
  // int pwmValueL = 0, pwmValueR = 0;
  // if (pidOutput < 0) {
  //   pwmValueL = calculatePWM(-pidOutput);
  // } else if (pidOutput > 0) {
  //   pwmValueR = calculatePWM(pidOutput);
  // }
  pwmOut = calculatePWM(pidOutput);

  printt("pwmOut: ", pwmOut, "\t");

  // Calculate Differential RPM from pwmOut
  calculateDifferentialPWM(output, pwmOut, (PWM_MAX - PWM_MIN)/2);

  printt("Left Fan PWM: ", output[1], "\t");
  printt("Right Fan PWM: ", output[0], "\n");
  
  // Write the actual PWM to the fan pins
  analogWrite(L_FAN_PIN, output[1]);
  analogWrite(R_FAN_PIN, output[0]);

  // Calculate commanded RPM based on actual PWM values being used
  commandedRPML = map(output[1], PWM_MIN, PWM_MAX, RPM_MIN, RPM_MAX);
  commandedRPMR = map(output[0], PWM_MIN, PWM_MAX, RPM_MIN, RPM_MAX);

  // Update LCD with the accurate commanded RPM values
  updateLCD(currentAngle, desiredAngle, pidOutput, commandedRPML, commandedRPMR);

  // Save desired angle into the next loop iteration
  lastDesiredAngle = desiredAngle;

  delay(100);

  idx++;
}


/**
 * @file DAC_Arduino_LCD.ino
 * @brief Read a TMP36 temperature sensor and show volts, C, and F on a 20x4
 *        LCD and the serial monitor, three times per second.
 *
 * Based on Adafruit's TMP36 example; see the credits below.
 */
//Original code from Adafruit
//Modified by Alexander Toorres on 1.20.24
//Debugging assistance provided by ChatGPT 4.0

#include <LiquidCrystal_I2C.h>

#include <Wire.h>

// Initialize the LCD
LiquidCrystal_I2C lcd(0x27, 20, 4); // Set the LCD I2C address

//TMP36 Pin Variables
int sensorPin = 2; //the analog pin the TMP36's Vout (sense) pin is connected to
                        //the resolution is 10 mV / degree centigrade with a
                        //500 mV offset to allow for negative temperatures
 
/*
 * setup() - this function runs once when you turn your Arduino on
 * We initialize the serial connection with the computer
 */
void setup()
{
  Serial.begin(9600);  //Start the serial connection with the computer
                       //to view the result open the serial monitor 

    // Initialize the LCD connected to the I2C module
  lcd.init();
  lcd.backlight();
}

 
void loop()                     // run over and over again
{
 //getting the voltage reading from the temperature sensor
 float reading = analogRead(sensorPin);  


 // converting that reading to voltage, for 3.3v arduino use 3.3
 float voltage = reading * 5.0;
 voltage /= 1024.0; 
 
 // print out the voltage
 Serial.print(voltage); Serial.println(" volts");
 Serial.print(reading); Serial.println(" raw");
 // now print out the temperature
 float temperatureC = (voltage - 0.5) * 100 ;  //converting from 10 mv per degree wit 500 mV offset
                                               //to degrees ((voltage - 500mV) times 100)
 Serial.print(temperatureC); Serial.println(" degrees C");
 
 // now convert to Fahrenheit
 float temperatureF = (temperatureC * 9.0 / 5.0) + 32.0;
 Serial.print(temperatureF); Serial.println(" degrees F");
 
//ADDITIONAL CODE: Output to LCD 

// Display the temperature and voltage on the LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Voltage: ");
  lcd.print(voltage);
  lcd.print(" V");

  lcd.setCursor(0, 1);
  lcd.print("Temp: ");
  lcd.print(temperatureC);
  lcd.print(" C");

  lcd.setCursor(0, 2);
  lcd.print("     (");
  lcd.print(temperatureF);
  lcd.print(" F)");

 delay(333);                                     //waiting a second
}
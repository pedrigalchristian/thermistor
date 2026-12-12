# Arduino sketches

Sketches from the temperature-control labs, opened directly in the Arduino
IDE (not built by PlatformIO).

| Sketch | What it does |
|---|---|
| `DAC_Arduino_LCD.ino` | Reads a TMP36 on A2 and shows volts, C, and F on the LCD and serial monitor. |
| `PWM_Control.ino` | Proportional heater control with a slow (20 s) software PWM on pin 13. |
| `display.ino` | Prints a test message on the 20x4 I2C LCD. |
| `finalproj.ino` | Early draft of the beam balancer (does not compile; see `src/main-finalproj.cpp`). |
| `sw-pid-controller.ino` | Empty PID skeleton (does not compile). |

Libraries: `LiquidCrystal_I2C`, `Adafruit MPU6050`, `Adafruit Unified Sensor`.

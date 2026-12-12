# thermistor

Code for a MECH 208 (mechatronics) course project in two parts:

1. **Temperature control.** A heater is read with a TMP36 temperature sensor
   and controlled from an Arduino, first with a threshold state machine and
   then with proportional control. MATLAB/Simulink models of the plant are
   used to pick controller gains.
2. **Final project: fan-driven beam balancer.** A beam pivots at its center
   with a fan at each end. An MPU6050 accelerometer measures the tilt, and a
   PID controller runs the two fans differentially to hold the angle chosen
   on a potentiometer. P, I, and D can each be switched on or off and tuned
   live, and a 20x4 LCD shows the angle, gains, fan speeds, and controller
   output.

## Repository layout

```
.
├── platformio.ini          # One PlatformIO environment per src/main-*.cpp
├── src/
│   ├── main-finalproj.cpp      # Two-fan beam balancer (final, Arduino Mega)
│   ├── main-finalprojdrone.cpp # Single-propeller/ESC variant (Arduino Mega)
│   ├── main-pid_controller.cpp # Early temperature PID prototype
│   ├── main-test.cpp           # Potentiometer-to-PWM test
│   └── main-input.cpp          # Serial echo test
├── arduino/                # Arduino IDE sketches from the temperature labs
│   ├── DAC_Arduino_LCD.ino     # Read TMP36, show temperature on LCD
│   ├── PWM_Control.ino         # Proportional heater control
│   ├── display.ino             # LCD test
│   └── finalproj.ino           # Early draft of the beam balancer
├── docs/                   # Schematic, block diagram, and Simulink plots
└── matlab/                 # Modeling and data analysis
    ├── plant.m                 # Plant step response and P/PD/PID tuning
    ├── state_machine_control.m # Bang-bang control with LED states
    ├── ArduinoDataPlotter.m    # Live-plot temperature from serial
    ├── SuperFigureSuperImposer.m # Overlay heating runs
    └── *.slx                   # Simulink models used by the scripts
```

## Hardware

| Part | Used for |
|---|---|
| Arduino Mega 2560 | Beam balancer controller (`finalproj`, `finalprojdrone`) |
| Arduino Uno | Tests and temperature labs |
| MPU6050 | Beam angle (I2C) |
| 20x4 I2C LCD (address 0x27) | Status display |
| 4 potentiometers (A0-A3) | P, I, D gains and angle setpoint |
| 4 toggle switches (pins 50-53) | Enable P, I, D; return to 0 degrees |
| 2 PWM fans (pins 12 and 10) | Beam actuators |
| ESC and brushless motor (pin 10) | Single-propeller variant |
| TMP36 and heater | Temperature labs |

## Building and uploading

Install [PlatformIO](https://platformio.org/). Each environment builds only
its own `src/main-<env>.cpp`:

```bash
pio run -e finalproj -t upload
pio device monitor -b 9600
```

| Environment | Board | Program |
|---|---|---|
| `finalproj` | Mega 2560 | Two-fan beam balancer |
| `finalprojdrone` | Mega 2560 | Single-propeller balancer |
| `pid_controller` | Uno | Temperature PID prototype |
| `test` | Uno | Potentiometer-to-PWM test |
| `input` | Uno | Serial echo test (uses 115200 baud) |

The sketches in `arduino/` are opened directly in the Arduino IDE.

## Using the beam balancer

1. Power on. The LCD shows `A:` (current angle) and `D:` (desired angle).
2. Turn the setpoint potentiometer to choose an angle between -15 and 15
   degrees, or flip the home switch to hold 0 degrees.
3. Turn on the P, I, and D switches you want and tune each gain with its
   potentiometer. Changing the setpoint resets the integral term to avoid
   windup.

## MATLAB

Open MATLAB in `matlab/` and run `plant` or `state_machine_control`. Both
need Simulink. `ArduinoDataPlotter` needs the serial port name changed to
match your board.

## Authors

Christian Pedrigal and Alexander Torres.

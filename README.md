# L298N Motor Control Project

An Arduino-based DC motor controller developed for an Electromechanical Devices and Interfacing (E.D.I.) laboratory project. A potentiometer sets the motor's speed and a push-button reverses its direction, through an L298N H-bridge motor driver. Developed in the Arduino IDE.

## Features

- Controls a DC motor's speed with a potentiometer, using PWM on the L298N's enable pin.
- Reverses the motor's direction each time the push-button is pressed.
- Stops the motor briefly before every direction change, to protect the motor and driver.
- Debounces the button with `millis()`, so speed control keeps responding while the button is held.
- Flashes the Arduino's built-in LED to confirm each button press.
- Reports the potentiometer reading and direction changes on the serial monitor (9600 baud).

## Equipment & Components

### Equipment
- Arduino Uno
- L298N motor driver
- DC motor
- DC power supply

### Components
- Potentiometer – 1× 2 kΩ
- Resistor – 1× 10 kΩ (pull-down for the push-button)
- Push-button
- Jumper wires

## Wiring

| Arduino Uno pin | Connected to | Purpose |
|-----------------|--------------|---------|
| D9 (PWM) | L298N ENA | Motor speed |
| D7 | L298N IN1 | Direction input 1 |
| D2 | L298N IN2 | Direction input 2 |
| D4 | Push-button, with 10 kΩ resistor to GND | Direction toggle (reads HIGH when pressed) |
| A0 | Potentiometer wiper (outer pins to 5 V and GND) | Speed setpoint |
| D13 | Built-in LED | Button-press indicator |
| GND | L298N GND | Common ground |

The motor connects to the L298N's OUT1 and OUT2 terminals, and the DC power supply connects to the L298N's motor supply and GND terminals.

| IN1 | IN2 | Motor |
|-----|-----|-------|
| HIGH | LOW | Forward |
| LOW | HIGH | Reverse |

Refer to the included image for the physical hardware layout.

## How It Works

1. Each loop, the Arduino reads the potentiometer (0–1023) and maps it to a PWM value (0–255) on ENA, which sets the motor's speed.
2. The button reading must stay the same for 50 ms before it counts as a press, which filters out contact bounce without pausing the programme.
3. On each press, the motor is stopped for 100 ms, IN1 and IN2 are swapped to reverse the direction, and the LED flashes.

## Notes

- This project requires the specified hardware setup to function.
- Circuit diagram provided as part of the E.D.I. laboratory materials. Used here for documentation purposes only.

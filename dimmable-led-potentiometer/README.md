# Dimmable LED Using a Potentiometer 

A manually controlled LED dimmer built on an Arduino. Turning a potentiometer changes the brightness of an LED smoothly from fully off to fully on, using PWM (Pulse Width Modulation).

![Platform](https://img.shields.io/badge/Platform-Arduino%20Uno-00979D)
![Simulator](https://img.shields.io/badge/Simulator-Tinkercad-orange)
![Language](https://img.shields.io/badge/Language-C%2FC%2B%2B-blue)

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Components Required](#components-required)
- [Circuit Description](#circuit-description)
- [Pin Mapping](#pin-mapping)
- [Working Principle](#working-principle)
- [Potentiometer to Brightness Table](#potentiometer-to-brightness-table)
- [Code Explanation](#code-explanation)
- [Simulation on Tinkercad](#simulation-on-tinkercad)
- [How to Run](#how-to-run)
- [Customization](#customization)
- [Troubleshooting](#troubleshooting)
- [Future Improvements](#future-improvements)
- [License](#license)
- [Author](#author)

## Overview

An Arduino cannot output a true analog voltage on its digital pins. Instead, it switches a pin ON and OFF very quickly, and the fraction of time the pin stays ON (the **duty cycle**) sets the average power delivered to the LED. A higher duty cycle looks brighter, and a lower one looks dimmer.

In this project, a potentiometer acts as the brightness knob. The Arduino reads the knob position with its 10-bit ADC (values 0 to 1023), converts it to an 8-bit PWM value (0 to 255), and writes that value to the LED pin. It is a good introduction to:

- Analog input with `analogRead()`
- PWM output with `analogWrite()`
- Scaling a value from one range to another
- Serial monitoring with `Serial.println()`

## Features

- Smooth, continuous brightness control from 0% to 100%
- Real-time response to the potentiometer position
- Live brightness value printed to the Serial Monitor
- Short, readable code with no external libraries
- Verified in the Tinkercad simulator

## Components Required

| Component | Quantity | Notes |
|---|---|---|
| Arduino Uno (or compatible) | 1 | LED must go on a PWM-capable pin |
| LED | 1 | Any colour |
| Resistor | 1 | 220 Ω to 330 Ω (current limiting) |
| Potentiometer | 1 | 10 kΩ recommended |
| Breadboard | 1 | |
| Jumper wires | As needed | |
| USB cable | 1 | For power and programming |

> **Note:** Always use a current-limiting resistor in series with the LED. Connecting an LED directly to an Arduino pin can damage the LED and the pin.

## Circuit Description

The circuit has two parts: the **input** (potentiometer on analog pin A3) and the **output** (LED on PWM pin D6).

**Circuit Implementation**

[Physical Circuit](images/circuit.png)

**Potentiometer wiring**

```
Pot pin 1 ──► 5V
Pot wiper (middle pin) ──► A3
Pot pin 3 ──► GND
```

**LED wiring**

```
Arduino D6 ──► Resistor ──► LED Anode (+)
                            LED Cathode (−) ──► GND
```

The potentiometer works as a voltage divider. The wiper outputs a voltage between 0 V and 5 V depending on the knob position, and the Arduino reads this voltage on A3.

## Pin Mapping

| Component | Arduino Pin | Type |
|---|---|---|
| Potentiometer wiper | A3 | Analog input |
| Potentiometer outer pins | 5V and GND | Power |
| LED (anode, via resistor) | D6 | PWM output |
| LED (cathode) | GND | Ground |

> **Note:** On the Arduino Uno, only pins 3, 5, 6, 9, 10 and 11 (marked with `~`) support PWM. Pin 6 outputs PWM at about 980 Hz, which is fast enough that the eye sees steady brightness instead of flicker.

## Working Principle

1. The Arduino reads the voltage on A3 using `analogRead()`, which returns an integer from 0 to 1023.
2. The reading is scaled to the PWM range of 0 to 255.
3. The scaled value is written to pin D6 using `analogWrite()`.
4. The PWM duty cycle changes in proportion to the knob position, so the LED brightness changes with it.
5. The value is printed to the Serial Monitor, and the loop repeats continuously.

**Scaling formula**

```
LEDval = (255 / 1023) × potVal
Duty cycle (%) = (LEDval / 255) × 100
```

## Potentiometer to Brightness Table

| Knob position | `potVal` | Wiper voltage | `LEDval` | `analogWrite` value | Duty cycle |
|---|---|---|---|---|---|
| Fully counter-clockwise | 0 | 0.00 V | 0.00 | 0 | 0% (OFF) |
| Quarter turn | 256 | 1.25 V | 63.81 | 63 | 24.7% |
| Half turn | 512 | 2.50 V | 127.62 | 127 | 49.8% |
| Three-quarter turn | 768 | 3.75 V | 191.44 | 191 | 74.9% |
| Fully clockwise | 1023 | 5.00 V | 255.00 | 255 | 100% (full) |

> `analogWrite()` accepts an integer, so the decimal part of `LEDval` is dropped (truncated) automatically.

## Code Explanation

### Full Source Code

The complete Arduino source code is available here:

[View Arduino Code](dimmable-led-potentiometer.ino)

### Line-by-line breakdown

**1. Variable declarations**

```cpp
int potpin=A3;
int bpin=6;
int potVal;
float LEDval;
```

- `potpin` stores the analog input pin for the potentiometer.
- `bpin` stores the PWM output pin for the LED.
- `potVal` holds the raw ADC reading (0 to 1023).
- `LEDval` holds the scaled brightness value (0 to 255). It is a `float` so the scaling keeps its decimal part until the value is written out.

**2. `setup()`**

```cpp
pinMode(potpin,INPUT);
pinMode(bpin,OUTPUT);
Serial.begin(9600);
```

Runs once at startup. It sets A3 as an input and D6 as an output, then starts serial communication at 9600 baud so values can be viewed in the Serial Monitor. (Analog pins default to input, so the first line is optional, but it makes the intent clear.)

**3. Reading the potentiometer**

```cpp
potVal=analogRead(potpin);
```

Reads the wiper voltage and converts it to a number from 0 (0 V) to 1023 (5 V).

**4. Scaling the value**

```cpp
LEDval=(255./1023.)*potVal;
```

Maps the 10-bit reading (0 to 1023) to the 8-bit PWM range (0 to 255). The decimal points in `255.` and `1023.` force floating-point division. Without them, `255/1023` would be integer division and give 0.

**5. Writing the PWM output**

```cpp
analogWrite(bpin,LEDval);
```

Sets the duty cycle on D6. A value of 0 keeps the LED off, 127 gives about 50% brightness, and 255 keeps it fully on.

**6. Serial output**

```cpp
Serial.println(LEDval);
```

Prints the scaled value (two decimal places by default) to the Serial Monitor, which is useful for checking the knob response.

**Worked example: `potVal` = 512 (knob at half turn)**

| Step | Calculation | Result |
|---|---|---|
| Read | `analogRead(A3)` | 512 |
| Scale | (255 / 1023) × 512 | 127.62 |
| Write | `analogWrite(6, 127.62)` | 127 (decimal dropped) |
| Duty cycle | 127 / 255 | about 49.8% |

## Simulation on Tinkercad

This circuit was simulated using Tinkercad Circuits.

**Tinkercad Circuit Design:** [View Circuit Screenshot](images/tinkercad-circuit.png)

**Tinkercad Simulation Output:** [View Simulation Screenshot](images/tinkercad-simulation.png)

**Live Simulation:** [Open Tinkercad Project](https://www.tinkercad.com/things/aJPo4OTtP7y-dimmable-led-using-a-potentiometer/editel?sharecode=GwrdFTYyehd2tHmdUhHT8HxKTeJ2DF92UEiZ8VcaBmA)

To reproduce it: create a new circuit, add an Arduino Uno, a breadboard, 1 LED, 1 resistor and 1 potentiometer, wire them as described in [Pin Mapping](#pin-mapping), open the Code panel, switch to Text, paste the code, and click Start Simulation. Click the potentiometer and drag its slider to change the brightness.

## How to Run

### Option 1: Tinkercad

1. Open the simulation link above (or rebuild it as described).
2. Click **Start Simulation**.
3. Click the potentiometer and move its slider to dim or brighten the LED.
4. Open the Serial Monitor to see the brightness value.

### Option 2: Physical hardware

1. Assemble the circuit using the [Pin Mapping](#pin-mapping).
2. Connect the Arduino to your computer via USB.
3. Open the sketch in the Arduino IDE.
4. Select the correct **Board** and **Port** under the Tools menu.
5. Click **Upload**.
6. Turn the potentiometer knob and watch the LED brightness change.

## Customization

| Goal | Change |
|---|---|
| Use a different LED pin | Edit `bpin` (must be a PWM pin: 3, 5, 6, 9, 10 or 11) |
| Use a different analog pin | Edit `potpin` |
| Limit maximum brightness | Scale to a lower maximum, for example `(128./1023.)*potVal` for about 50% |
| Cleaner scaling | Replace the formula with `map(potVal, 0, 1023, 0, 255)` |
| Slow down the Serial output | Add `delay(100);` at the end of `loop()` |

## Troubleshooting

| Problem | Likely cause and fix |
|---|---|
| LED stays off | Check LED polarity (long leg is the anode), resistor, and GND connection |
| LED only switches on and off, with no dimming | LED is on a non-PWM pin. Move it to a pin marked `~` |
| Brightness does not change | Check that the potentiometer wiper (middle pin) goes to A3 |
| Dimming works backwards | Swap the potentiometer's 5V and GND outer connections |
| Serial Monitor shows garbage | Set the baud rate to 9600 |
| Serial Monitor scrolls too fast | Add a short `delay()` in `loop()` |

## Future Improvements

- Use `map()` for cleaner scaling code
- Add a smoothing filter to reduce noise in the potentiometer reading
- Control the brightness of an RGB LED with three potentiometers
- Add a push button to switch between manual dimming and an automatic fade
- Display the brightness percentage on an LCD

## License

This project is licensed under the [MIT License](../LICENSE).

## Author

**Ojasvi Rawat**

BTech in Electronics & Communication

Manipal Institute of Technology

# Voltage Level Warning System (Potentiometer + 3 LEDs)

An Arduino project that reads a voltage from a **potentiometer** and shows its level using three LEDs: **green** for safe, **blue** for medium, and **red** for high. Simulated on [Tinkercad Circuits](https://www.tinkercad.com/circuits).

![Platform](https://img.shields.io/badge/platform-Arduino-00979D)
![Simulator](https://img.shields.io/badge/simulated%20on-Tinkercad-orange)
![Language](https://img.shields.io/badge/language-C%2FC%2B%2B-blue)

---

## Table of Contents

- [Overview](#overview)
- [Demo](#demo)
- [Components Required](#components-required)
- [Circuit Diagram & Connections](#circuit-diagram--connections)
- [How It Works](#how-it-works)
- [Source Code](#source-code)
- [Code Explanation](#code-explanation)
- [Voltage Level Table](#voltage-level-table)
- [Getting Started](#getting-started)
- [Customization](#customization)
- [Troubleshooting](#troubleshooting)
- [Key Concepts Learned](#key-concepts-learned)
- [License](#license)

---

## Overview

A potentiometer acts as an adjustable voltage source. The Arduino measures that voltage on an analog input, compares it with two thresholds (**2.5 V** and **3.5 V**), and lights exactly one of three LEDs to indicate the current level. The voltage is also printed to the Serial Monitor for live monitoring.

**Highlights**

- Three-level indication: safe, medium, and high
- Only one LED is on at any time
- Live voltage readout on the Serial Monitor
- Thresholds are easy to change in code
- Beginner-friendly: one potentiometer, three LEDs, three resistors, one Arduino

---

## Demo

- [View Tinkercad Circuit Design](images/tinkercad-circuit.png)
- [View Tinkercad Simulation Screenshot](images/tinkercad-simulation.png)
- [View Physical Circuit](images/circuit.png)

🔗 **Live Simulation:** [Open Tinkercad Project]https://www.tinkercad.com/things/4Y8xXGpS0Eu-voltagelevelwarning/editel?sharecode=mRX9ehdNyB5wJpzp5DyuJo6l8L_HOpAdEvnCbZ3K8Zo

---

## Components Required

| Qty | Component | Notes |
|---|---|---|
| 1 | Arduino Uno R3 | Any board with an analog input works |
| 1 | Potentiometer (10 kΩ typical) | Provides the variable voltage |
| 1 | Green LED | Safe level |
| 1 | Blue LED | Medium level |
| 1 | Red LED | High level |
| 3 | Resistors (330 Ω) | One per LED, current limiting |
| 1 | Breadboard | For prototyping |
| — | Jumper wires | |

---

## Circuit Diagram & Connections

**Potentiometer**

| From | To |
|---|---|
| Potentiometer pin 1 (outer) | Arduino **5V** |
| Potentiometer pin 2 (wiper, middle) | Arduino **A3** |
| Potentiometer pin 3 (outer) | Arduino **GND** |

**LEDs**

| From | To |
|---|---|
| Arduino **D2** | Resistor → Green LED **anode** (long leg, +) |
| Arduino **D8** | Resistor → Blue LED **anode** (long leg, +) |
| Arduino **D12** | Resistor → Red LED **anode** (long leg, +) |
| All LED **cathodes** (short leg, −) | Arduino **GND** |

> ⚠️ Always use a current-limiting resistor in series with each LED. Without it, the LED and the Arduino pin can be damaged.

---

## How It Works

A potentiometer is a variable voltage divider. With its outer pins on 5 V and GND, the wiper pin outputs a voltage anywhere between 0 V and 5 V, depending on the knob position.

The Arduino's 10-bit ADC converts this voltage to a number from **0 to 1023**, using `analogRead()`. The program converts that number back to volts:

```
Voltage = ADC value × (5.0 / 1023.0)
```

One ADC step is about **4.89 mV**.

The voltage is then compared with two thresholds:

| Voltage | Level | LED |
|---|---|---|
| ≤ 2.5 V | Safe | Green |
| > 2.5 V and ≤ 3.5 V | Medium | Blue |
| > 3.5 V | High | Red |

> **Note:** 2.5 V and 3.5 V are not exact ADC steps (they fall at 511.5 and 716.1). Because the ADC only returns whole numbers, the readings never equal these values exactly. The `<=` comparisons still guarantee there is no gap between levels.

---

## Source Code

The complete Arduino source code is available here:

📄 [View Voltage Level Warning Arduino Code](voltage_level_warning.ino)

---

## Code Explanation

### 1. Pin and variable declarations

```cpp
int Mypin = A3;
int readvalue;
float V2;
int pinred = 12;
int pinblue = 8;
int pingreen = 2;
```

Stores each pin number in a variable so it can be changed in one place. `readvalue` holds the raw ADC reading (an integer), and `V2` holds the converted voltage (a decimal, so it must be a `float`). `Mypin` is the analog input connected to the potentiometer wiper.

### 2. `setup()`: runs once

```cpp
Serial.begin(9600);
pinMode(pinred, OUTPUT);
pinMode(pinblue, OUTPUT);
pinMode(pingreen, OUTPUT);
```

Starts serial communication at 9600 baud and configures the three LED pins as outputs. The analog input pin does not need `pinMode()`.

### 3. `loop()`: runs repeatedly

**Reading and converting the voltage**

```cpp
readvalue = analogRead(Mypin);
V2 = (5.0 / 1023.0) * readvalue;
Serial.println(V2);
```

| Part | Meaning |
|---|---|
| `analogRead(Mypin)` | Reads the wiper voltage as a value from 0 to 1023 |
| `(5.0 / 1023.0) * readvalue` | Converts the ADC value to volts |
| `Serial.println(V2)` | Prints the voltage to the Serial Monitor |

**Selecting the LED**

```cpp
digitalWrite(pingreen, V2 <= 2.5);
digitalWrite(pinblue, V2 > 2.5 && V2 <= 3.5);
digitalWrite(pinred, V2 > 3.5);
```

| LED | Condition | On when |
|---|---|---|
| Green | `V2 <= 2.5` | Voltage is in the safe range |
| Blue | `V2 > 2.5 && V2 <= 3.5` | Voltage is in the medium range |
| Red | `V2 > 3.5` | Voltage is in the high range |

A comparison evaluates to `true` or `false`, which `digitalWrite()` treats as `HIGH` or `LOW`. The three conditions do not overlap and together cover every voltage, so exactly one LED is on at any time.

**Delay**

```cpp
delay(250);
```

Waits 250 ms between readings, so the voltage is sampled about 4 times per second.

### 4. Why all three LEDs are written every loop

`digitalWrite()` keeps a pin in its last state. Because each LED is written on every pass with its own condition, an LED turns off as soon as its condition becomes false. This avoids the common bug where an LED lit earlier stays on after the voltage moves to another level.

---

## Voltage Level Table

| LED | Voltage range | ADC range (`analogRead`) |
|---|---|---|
| Green (safe) | 0 V to 2.5 V | 0 to 511 |
| Blue (medium) | above 2.5 V to 3.5 V | 512 to 716 |
| Red (high) | above 3.5 V to 5 V | 717 to 1023 |

---

## Getting Started

### Option A: Tinkercad (no hardware)

1. Open the simulation link above (or build the circuit from the connection tables).
2. Paste the code into the **Code → Text** editor.
3. Click **Start Simulation**.
4. Open the **Serial Monitor** and turn the potentiometer knob. The voltage readout changes and the LEDs switch levels.

### Option B: Real hardware (Arduino IDE)

1. Wire the circuit as described in [Connections](#circuit-diagram--connections).
2. Open the Arduino IDE and paste the code into a new sketch.
3. Select **Tools → Board → Arduino Uno** and the correct **Port**.
4. Click **Upload**.
5. Open the **Serial Monitor** (9600 baud) and turn the potentiometer. The LEDs should change as the voltage crosses 2.5 V and 3.5 V.

---

## Customization

| Goal | Change |
|---|---|
| Different thresholds | Change `2.5` and `3.5` in the three `digitalWrite()` conditions |
| Faster or slower response | Change the `delay(250)` value |
| Use other pins | Change the pin numbers in the declarations |
| Add an audible warning | Connect a buzzer and drive it with the same condition as the red LED (`V2 > 3.5`) |
| Stop flicker near a threshold | Add hysteresis, e.g. switch up at 3.5 V but switch down only below 3.4 V |
| Different board voltage (3.3 V) | Replace `5.0` with `3.3` in the voltage conversion |

---

## Troubleshooting

| Problem | Likely cause | Fix |
|---|---|---|
| No LED lights | LEDs reversed | Swap the legs: long leg (anode) toward the resistor/pin |
| Voltage always 0 or always 5 | Outer potentiometer pins not on 5V and GND | Recheck the potentiometer wiring |
| Voltage does not change | Wiper not connected to A3 | Connect the middle pin to A3 |
| More than one LED stays on | An LED is only ever turned on, never off | Write all three LEDs every loop, as in the code above |
| Serial Monitor shows garbage | Wrong baud rate | Set the Serial Monitor to 9600 |
| Nothing happens on hardware | Wrong board/port | Recheck Tools → Board and Port |

---

## Key Concepts Learned

- Reading analog voltages with `analogRead()` and the 10-bit ADC
- Converting an ADC value to volts
- How a potentiometer works as a variable voltage divider
- Using comparison expressions directly as `digitalWrite()` values
- Why every output must be written on each loop
- Monitoring values with the Serial Monitor
- ADC quantization and why exact threshold values are never read

---

## License

Released under the [MIT License](../LICENSE).

---

## Author

**Ojasvi Rawat**

Electronics and Communication Engineering  
MIT Manipal

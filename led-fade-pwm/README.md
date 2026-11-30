# LED Fade (PWM Breathing Effect)

An Arduino project that gradually **brightens** and then gradually **dims** an LED using Pulse Width Modulation (PWM). Simulated on [Tinkercad Circuits](https://www.tinkercad.com/circuits).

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
- [Brightness Sequence](#brightness-sequence)
- [Getting Started](#getting-started)
- [Customization](#customization)
- [Troubleshooting](#troubleshooting)
- [Key Concepts Learned](#key-concepts-learned)
- [License](#license)

---

## Overview

Digital pins can only output `HIGH` (5 V) or `LOW` (0 V), so an LED connected to one is either fully on or fully off. This project uses **PWM** on pin 3 to simulate intermediate voltage levels, producing a smooth, stepped fade-in and fade-out cycle that repeats forever.

**Highlights**

- Fade-up from off to full brightness, then fade-down back to off
- Uses a single PWM-capable pin (D3)
- Fully configurable step size and speed
- Beginner-friendly: one LED, one resistor, one Arduino

---

## Demo

- [View Tinkercad Circuit Design](images/tinkercad-circuit.png)
- [View Tinkercad Simulation Screenshot](images/tinkercad-simulation.png)
- [View Physical Circuit](images/circuit.png)

🔗 **Live Simulation:** [Open Tinkercad Project]https://www.tinkercad.com/things/fJqECpO6Xtu-led-fade-pwm/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard&sharecode=acSiAhWkBoEi7-6byuxxKiCrOqmjbV6QXyOUBdRwrEc

---

## Components Required

| Qty | Component | Notes |
|---|---|---|
| 1 | Arduino Uno R3 | Any board with a PWM pin on D3 works |
| 1 | LED (any color) | 5 mm standard |
| 1 | Resistor (330 Ω typical) | Current limiting; use the value from your circuit |
| 1 | Breadboard | For prototyping |
| — | Jumper wires | |

---

## Circuit Diagram & Connections

| From | To |
|---|---|
| Arduino **D3** | Resistor (one end) |
| Resistor (other end) | LED **anode** (long leg, +) |
| LED **cathode** (short leg, −) | Arduino **GND** |

> ⚠️ Always use a current-limiting resistor in series with the LED. Without it, the LED and the Arduino pin can be damaged.

---

## How It Works

PWM switches a pin rapidly between HIGH and LOW. The fraction of each cycle spent HIGH is the **duty cycle**. Because the switching is too fast for the eye to see, the LED appears dimmer or brighter depending on that fraction.

On Arduino, `analogWrite(pin, value)` takes a value from **0 to 255**:

| Value | Duty cycle | Perceived result |
|---|---|---|
| 0 | 0 % | LED off |
| 127 | ~50 % | Medium brightness |
| 255 | 100 % | Full brightness |

The program steps the value upward in increments of 35 with a 600 ms pause between steps, then steps it back down, and repeats.

> **Note:** `analogWrite()` only works on pins marked with a tilde (**~**) on the Uno: 3, 5, 6, 9, 10, 11.

---

## Source Code

The complete Arduino source code is available here:

📄 [View LED Fade Arduino Code](led_fade_pwm.ino)

---

## Code Explanation

### 1. Pin declaration

```cpp
int led=3;
```

Stores the LED pin number in a variable so it can be changed in one place. Pin 3 supports PWM.

### 2. `setup()`: runs once

```cpp
pinMode(led,OUTPUT);
```

Configures pin 3 as an output so the Arduino can drive current to the LED.

### 3. `loop()`: runs repeatedly

**Fade-up loop**

```cpp
for(int bright=0; bright<256; bright+=35)
{
  analogWrite(led,bright);
  delay(600);
}
```

| Part | Meaning |
|---|---|
| `bright=0` | Start with the LED off |
| `bright<256` | Keep going while the value is within the valid PWM range |
| `bright+=35` | Increase brightness by 35 each step |
| `analogWrite(led,bright)` | Set the PWM duty cycle on pin 3 |
| `delay(600)` | Hold that brightness for 600 ms |

**Fade-down loop**

```cpp
for(int bright=255; bright>=0; bright-=35)
{
  analogWrite(led,bright);
  delay(600);
}
```

Starts at full brightness (255) and decreases by 35 each step until the value would go below 0.

### 4. Timing

- Steps per fade-up: **8** (0 → 245)
- Steps per fade-down: **8** (255 → 10)
- Time per step: **600 ms**
- One complete cycle: 16 steps × 600 ms = **9.6 seconds**

### 5. Why the values don't land exactly on 255 and 0

255 is not a multiple of 35, so the two loops don't end exactly on the limits. This is expected behavior, not a bug:

- The fade-up loop stops at **245** (the next value, 280, fails the `< 256` check).
- The fade-down loop **begins at 255**, so the LED peaks at full brightness there.
- The fade-down loop ends at **10** (the next value, −25, fails the `>= 0` check). The LED reaches 0 when the next `loop()` iteration starts.

---

## Brightness Sequence

| Phase | PWM values sent to D3 |
|---|---|
| Fade up | 0, 35, 70, 105, 140, 175, 210, 245 |
| Fade down | 255, 220, 185, 150, 115, 80, 45, 10 |
| Repeat | back to 0 |

---

## Getting Started

### Option A: Tinkercad (no hardware)

1. Open the simulation link above (or build the circuit from the connection table).
2. Paste the code into the **Code → Text** editor.
3. Click **Start Simulation**.

### Option B: Real hardware (Arduino IDE)

1. Wire the circuit as described in [Connections](#circuit-diagram--connections).
2. Open the Arduino IDE and paste the code into a new sketch.
3. Select **Tools → Board → Arduino Uno** and the correct **Port**.
4. Click **Upload**.
5. The LED should begin fading up and down.

---

## Customization

| Goal | Change |
|---|---|
| Smoother fade | Reduce the step (e.g., `bright+=5`) and the delay (e.g., `delay(30)`) |
| Faster cycle | Lower the `delay()` value |
| Slower cycle | Raise the `delay()` value |
| Use another pin | Change `int led=3;` to another PWM pin (5, 6, 9, 10, 11) |
| Land exactly on 0 and 255 | Use a step that divides 255 evenly: 3, 5, 15, 17, 51, 85 |

---

## Troubleshooting

| Problem | Likely cause | Fix |
|---|---|---|
| LED never lights | LED reversed | Swap the legs: long leg (anode) toward the resistor/D3 |
| LED only blinks on/off | Non-PWM pin used | Move to a `~` pin |
| LED very dim at all levels | Resistor value too high | Try 220 Ω |
| Nothing happens on hardware | Wrong board/port | Recheck Tools → Board and Port |

---

## Key Concepts Learned

- Pulse Width Modulation (PWM) and duty cycle
- Using `analogWrite()` on PWM-capable pins
- Nested use of `for` loops for ramping values
- How loop bounds and step sizes affect the end values

---

## License

Released under the [MIT License](../LICENSE).

---

## Author

**Ojasvi Rawat**

Electronics and Communication Engineering  
MIT Manipal



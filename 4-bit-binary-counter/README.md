# 4-Bit Binary Counter Using LEDs (Arduino)

A simple 4-bit binary up-counter built on an Arduino. Four LEDs display the binary value of a counter that steps from `0000` to `1111` (0 to 15) and then wraps around, one count every 700 ms.

> Part of the **[Basic Circuits](../../)** collection. See the [main README](../../README.md) for other projects.

![Platform](https://img.shields.io/badge/platform-Arduino-00979D)
![Simulator](https://img.shields.io/badge/simulated%20on-Tinkercad-orange)
![Language](https://img.shields.io/badge/language-C%2FC%2B%2B-blue)

---

## Table of Contents

1. [Overview](#overview)
2. [Features](#features)
3. [Components Required](#components-required)
4. [Circuit Description](#circuit-description)
5. [Pin Mapping](#pin-mapping)
6. [Working Principle](#working-principle)
7. [Counting Sequence (Truth Table)](#counting-sequence-truth-table)
8. [Code Explanation](#code-explanation)
9. [Simulation on Tinkercad](#simulation-on-tinkercad)
10. [How to Run](#how-to-run)
11. [Repository Structure](#repository-structure)
12. [Customization](#customization)
13. [Troubleshooting](#troubleshooting)
14. [Future Improvements](#future-improvements)
15. [License](#license)
16. [Author](#author)

---

## Overview

A binary counter represents a number using bits, where each bit is either `0` (off) or `1` (on). With 4 bits, the counter has 2⁴ = **16 unique states** (0 to 15).

This project drives four LEDs from four Arduino digital pins. Each LED represents one bit of the counter, so the lit pattern directly shows the current count in binary. It is a good introduction to:

- Digital outputs on a microcontroller
- Binary number representation
- Bitwise operations in C/C++
- Nested loops and timing with `delay()`

## Features

- Counts continuously from 0 to 15 and repeats
- Visual binary output on 4 LEDs
- Adjustable counting speed (700 ms per step by default)
- Compact, readable code using an array and bitwise shifts
- Verified in the Tinkercad simulator

## Components Required

| Component              | Quantity | Notes                                   |
| ---------------------- | -------- | --------------------------------------- |
| Arduino Uno (or compatible) | 1   | Any board with 4 free digital pins      |
| LEDs                   | 4        | Any colour; same colour recommended     |
| Resistors              | 4        | 220 Ω to 330 Ω (current limiting)       |
| Breadboard             | 1        |                                         |
| Jumper wires           | As needed |                                        |
| USB cable              | 1        | For power and programming               |

> **Note:** Always use a current-limiting resistor in series with each LED. Connecting an LED directly to an Arduino pin can damage the LED and the pin.

## Circuit Description

Each LED is wired in the same way:

```
Arduino Pin ──► Resistor (220 Ω) ──► LED Anode (+)
                                     LED Cathode (−) ──► GND
```

All four LED cathodes share a common ground connection to the Arduino `GND` pin.

## Pin Mapping

| Bit Position | Significance        | Arduino Pin | Array Index |
| ------------ | ------------------- | ----------- | ----------- |
| Bit 0        | LSB (least significant) | D2      | `led[0]`    |
| Bit 1        |                     | D3          | `led[1]`    |
| Bit 2        |                     | D4          | `led[2]`    |
| Bit 3        | MSB (most significant)  | D5      | `led[3]`    |

With this mapping, if the LEDs are placed on the breadboard in order D2 → D5 from left to right, the binary number reads **right to left** (the MSB is on the right). Reverse the physical order if you prefer the conventional left-to-right MSB layout.

## Working Principle

1. The Arduino keeps a counter variable, `num`, that runs from 0 to 15.
2. For each value of `num`, the program extracts each of its 4 bits.
3. Each bit is written to its matching LED pin: `1` → `HIGH` (LED on), `0` → `LOW` (LED off).
4. The program waits 700 ms so the pattern can be seen.
5. The counter increments, and the process repeats. After `1111` (15), the outer loop restarts at `0000`.

A full cycle takes 16 × 700 ms = **11.2 seconds**.

## Counting Sequence (Truth Table)

| Decimal | D5 (Bit 3) | D4 (Bit 2) | D3 (Bit 1) | D2 (Bit 0) | Binary |
| ------- | ---------- | ---------- | ---------- | ---------- | ------ |
| 0       | 0 | 0 | 0 | 0 | 0000 |
| 1       | 0 | 0 | 0 | 1 | 0001 |
| 2       | 0 | 0 | 1 | 0 | 0010 |
| 3       | 0 | 0 | 1 | 1 | 0011 |
| 4       | 0 | 1 | 0 | 0 | 0100 |
| 5       | 0 | 1 | 0 | 1 | 0101 |
| 6       | 0 | 1 | 1 | 0 | 0110 |
| 7       | 0 | 1 | 1 | 1 | 0111 |
| 8       | 1 | 0 | 0 | 0 | 1000 |
| 9       | 1 | 0 | 0 | 1 | 1001 |
| 10      | 1 | 0 | 1 | 0 | 1010 |
| 11      | 1 | 0 | 1 | 1 | 1011 |
| 12      | 1 | 1 | 0 | 0 | 1100 |
| 13      | 1 | 1 | 0 | 1 | 1101 |
| 14      | 1 | 1 | 1 | 0 | 1110 |
| 15      | 1 | 1 | 1 | 1 | 1111 |

## Code Explanation

### Full source

```cpp
int led[] = {2, 3, 4, 5};

void setup() 
{
  for (int i=0;i<4;++i)
  {
    pinMode(led[i],OUTPUT);
  }
}

void loop() 
{
  for (int num=0;num<16;++num) 
  {
    for (int i=0;i<4;++i) 
    {
      int bitValue=(num >> i) & 1;
      digitalWrite(led[i],bitValue);
    }
    delay(700);
  }
}
```

### Line-by-line breakdown

**1. Pin array**

```cpp
int led[] = {2, 3, 4, 5};
```

Stores the four LED pin numbers in an array. The index matches the bit position: `led[0]` is the LSB and `led[3]` is the MSB. Using an array keeps the code compact and makes it easy to change pins in one place.

**2. `setup()`**

```cpp
for (int i=0;i<4;++i)
{
  pinMode(led[i],OUTPUT);
}
```

Runs once at startup. Loops through the array and configures each LED pin as an `OUTPUT`.

**3. `loop()`: outer loop**

```cpp
for (int num=0;num<16;++num)
```

Generates the counter values 0 through 15. This is the decimal value shown in binary on the LEDs.

**4. `loop()`: inner loop and bit extraction**

```cpp
for (int i=0;i<4;++i)
{
  int bitValue=(num >> i) & 1;
  digitalWrite(led[i],bitValue);
}
```

For each bit position `i`:

- `num >> i` shifts the bits of `num` to the right by `i` places, moving bit `i` into the least significant position.
- `& 1` masks every other bit, leaving only that single bit (`0` or `1`).
- `digitalWrite(led[i], bitValue)` turns the LED on for `1` (`HIGH`) or off for `0` (`LOW`).

**Worked example: `num = 5` (binary `0101`)**

| `i` | `num >> i` (binary) | `& 1` | Pin | LED state |
| --- | ------------------- | ----- | --- | --------- |
| 0   | `0101`              | 1     | D2  | ON        |
| 1   | `0010`              | 0     | D3  | OFF       |
| 2   | `0001`              | 1     | D4  | ON        |
| 3   | `0000`              | 0     | D5  | OFF       |

**5. Delay**

```cpp
delay(700);
```

Holds the current pattern on the LEDs for 700 ms before moving to the next count. Because `loop()` repeats forever, the counter wraps from 15 back to 0 automatically.

## Simulation on Tinkercad

This circuit was simulated on [Tinkercad Circuits](https://www.tinkercad.com/circuits) before building.

- **Simulation link:** `<add your Tinkercad project link here>`
- **Screenshot:** add an image to `/images` and embed it:

```markdown
![Tinkercad Simulation](images/tinkercad-simulation.png)
```

To reproduce it: create a new circuit, add an Arduino Uno, a breadboard, 4 LEDs and 4 resistors, wire them as described in [Pin Mapping](#pin-mapping), open the **Code** panel, switch to **Text**, paste the code, and click **Start Simulation**.

## How to Run

### Option 1: Tinkercad

1. Open the simulation link above (or rebuild it as described).
2. Click **Start Simulation**.
3. Watch the LEDs count in binary.

### Option 2: Physical hardware

1. Assemble the circuit using the [Pin Mapping](#pin-mapping).
2. Connect the Arduino to your computer via USB.
3. Open the sketch in the [Arduino IDE](https://www.arduino.cc/en/software).
4. Select the correct **Board** and **Port** under the *Tools* menu.
5. Click **Upload**.

## Repository Structure

This project lives in its own folder inside the **Basic Circuits** repository:

```
basic-circuits/
├── README.md                       # Repo-level index of all circuits
├── <first-circuit>/
└── 4-bit-binary-counter/           # This project
    ├── binary_counter/
    │   └── binary_counter.ino      # Arduino sketch
    ├── images/
    │   ├── circuit-diagram.png     # Schematic / wiring diagram
    │   └── tinkercad-simulation.png
    └── README.md                   # This file
```

Adjust folder names to match your actual layout. Note: the Arduino IDE requires a `.ino` file to sit inside a folder with the same name (e.g. `binary_counter/binary_counter.ino`).

## Customization

| Goal                    | Change                                               |
| ----------------------- | ---------------------------------------------------- |
| Faster / slower counting | Edit the value in `delay(700)` (milliseconds)       |
| Use different pins      | Edit the `led[]` array                               |
| More bits (e.g. 8-bit)  | Add pins to `led[]`, and change `4` to the bit count and `16` to `2^bits` in the loops |
| Count down              | Change the outer loop to `for (int num=15; num>=0; --num)` |

## Troubleshooting

| Problem                          | Likely cause and fix                                          |
| -------------------------------- | ------------------------------------------------------------- |
| No LEDs light up                 | Check GND connection, resistor placement, and LED polarity (long leg is the anode) |
| One LED never lights             | Reversed LED, loose jumper, or wrong pin                      |
| Pattern looks mirrored           | LED order on the breadboard is reversed relative to bit order |
| Upload fails                     | Wrong board or port selected in the Arduino IDE               |

## Future Improvements

- Add a push button to increment the count manually
- Add a reset button
- Display the count on a 7-segment display alongside the LEDs
- Replace `delay()` with `millis()` for non-blocking timing
- Extend to an 8-bit counter using a shift register (e.g. 74HC595)

## License

This project is licensed under the MIT License. Add a `LICENSE` file to the repository root.

## Author

**Ojasvi**
Btech in Electronics & Communication
Manipal Institute of Technology 


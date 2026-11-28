# Project 01: Three LED Sequential Blinker

## 1. Project Overview

This is my first practical electronics project using an Arduino UNO R4-compatible board. The project demonstrates sequential control of three LEDs using digital output pins.

## 2. Components Required

- Arduino UNO R4-compatible board
- 3 LEDs
- 3 × 330Ω resistors
- Breadboard
- Jumper wires

## 3. Pin Connections

| Arduino Pin | LED Connection |
|---|---|
| Digital Pin 2 | LED 1 Anode (+) |
| Digital Pin 7 | LED 2 Anode (+) |
| Digital Pin 8 | LED 3 Anode (+) |

The cathode (-) of each LED is connected to GND through its own resistor.

## 4. Resistor Details

| Parameter | Details |
|---|---|
| Quantity | 3 |
| Resistance | 330Ω each |
| Connection | One resistor in series with each LED |
| Purpose | Limits current and protects the LEDs |

## 5. Working Principle

The Arduino controls three LEDs through digital output pins. Each LED turns ON and OFF sequentially using different time delays.

## 6. Programming

- **Software:** Arduino IDE
- **Language:** Arduino C/C++
- **Microcontroller:** Renesas RA4M1

## 7. Simulation

Tinkercad simulation link: To be added.

## 8. Results

Photographs and simulation results will be added after completing the circuit documentation.

## 9. Physical Circuit

![Three LED Sequential Blinker](images/physical_circuit.jpg)

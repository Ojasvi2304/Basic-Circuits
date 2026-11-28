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

**Simulation Software:** Tinkercad Circuits

**Simulation Board:** Arduino UNO

The circuit was successfully assembled and simulated using Tinkercad. All three LEDs blink sequentially according to the programmed time delays.

**Simulation Link:** https://www.tinkercad.com/things/8DROzFbfaXL-three-led-sequential-blinker/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard&sharecode=RxdIc9b6c-yjyxqGAA37-qOySeIiugmMb2cFMfYFtHw

**Note:** The physical circuit uses an Arduino UNO R4-compatible board powered by the Renesas RA4M1 microcontroller, whereas the Tinkercad simulation uses the Arduino UNO. The circuit connections and program logic remain the same.

## 8. Results

- Successfully assembled the three-LED sequential blinking circuit on a physical breadboard.
- Successfully uploaded and executed the Arduino program.
- Verified sequential blinking of all three LEDs.
- Successfully simulated the circuit using Tinkercad.
- Observed the expected LED behaviour in both physical hardware and simulation.

## 9. Physical Circuit

The circuit was implemented using an Arduino UNO R4-compatible board and a breadboard.

**Hardware Verification:** Successful

![Physical Circuit](images/physical_circuit.jpg)

## 10. Learning Outcomes

- Understanding Arduino digital output pins.
- Learning basic LED interfacing.
- Understanding current-limiting resistors.
- Writing and uploading Arduino programs.
- Understanding delay() and sequential execution.

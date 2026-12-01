# Verification of Ohm's Law Using a Digital Multimeter

A series resistor circuit powered from an Arduino 5 V pin, used to verify Ohm's Law (V = I × R) and Kirchhoff's Voltage Law (KVL) by comparing multimeter readings with theoretical values. The circuit was designed and simulated in Tinkercad, then built on a physical breadboard.

![Simulator](https://img.shields.io/badge/simulated%20on-Tinkercad-orange)
---

## Table of Contents

1. [Objective](#objective)
2. [Theory](#theory)
3. [Components Required](#components-required)
4. [Circuit Description](#circuit-description)
5. [Procedure](#procedure)
6. [Tinkercad Simulation](#tinkercad-simulation)
7. [Theoretical Calculations](#theoretical-calculations)
8. [Observations (Physical Build)](#observations-physical-build)
9. [Error Analysis](#error-analysis)
10. [Discussion](#discussion)
11. [Limitations and Future Work](#limitations-and-future-work)
12. [Conclusion](#conclusion)

---

## Objective

- Verify Ohm's Law by comparing calculated voltage drops with those measured by a digital multimeter (DMM).
- Verify that the voltage drops in a series circuit sum to the supply voltage (KVL).
- Quantify the deviation between theoretical and observed values and identify its likely sources.

## Theory

**Ohm's Law** states that the current through a conductor is directly proportional to the voltage across it:

```text
V = I × R
```

**Series circuit.** Resistors connected end to end carry the same current, and their resistances add:

```text
R_total = R1 + R2
I       = V_supply / R_total
```

**Voltage divider.** The supply voltage divides across the resistors in proportion to their resistance:

```text
V_R1 = V_supply × R1 / (R1 + R2)
V_R2 = V_supply × R2 / (R1 + R2)
```

**Kirchhoff's Voltage Law.** The sum of the voltage drops around a closed loop equals the supply voltage:

```text
V_supply = V_R1 + V_R2
```

## Components Required

| **Component**      | **Specification**      | **Quantity** |
| ------------------ | ---------------------- | ------------ |
| Arduino board      | 5 V output pin and GND | 1            |
| Breadboard         | Standard solderless    | 1            |
| Resistor R1        | 330 Ω                  | 1            |
| Resistor R2        | 220 Ω                  | 1            |
| Digital multimeter | DC voltage mode        | 1            |
| Jumper wires       | Male-to-male           | As required  |

> The Arduino is used only as a 5 V DC source. **No sketch or firmware is required**, so this project contains no code.

## Circuit Description

**Physical Circuit Implementation:**

[View Physical Circuit](images/circuit.png)

R1 (330 Ω) and R2 (220 Ω) are connected in series between the Arduino 5 V pin and GND.

```text
Arduino 5V ──[ R1 = 330 Ω ]──┬──[ R2 = 220 Ω ]── Arduino GND
                             │
                        junction node
```

The multimeter is connected **in parallel** with the element being measured:

| **Measurement**           | **Probe placement**                         |
| ------------------------- | ------------------------------------------- |
| Supply voltage (V_supply) | Across the 5 V pin and GND                  |
| Voltage across R1 (V_R1)  | Across both terminals of the 330 Ω resistor |
| Voltage across R2 (V_R2)  | Across both terminals of the 220 Ω resistor |

## Procedure

1. Build the circuit in Tinkercad and confirm the expected voltage drops in simulation.
2. Place R1 and R2 in series on the breadboard.
3. Connect one end of R1 to the Arduino 5 V pin and one end of R2 to GND.
4. Power the Arduino.
5. Set the multimeter to the DC voltage range.
6. Measure V_supply across the 5 V pin and GND.
7. Measure V_R1 across the 330 Ω resistor.
8. Measure V_R2 across the 220 Ω resistor.
9. Record all readings and compare them with the theoretical values.

## Tinkercad Simulation

The circuit was designed and simulated using Tinkercad Circuits before physical implementation.

- **Tinkercad Circuit Design:** [View Circuit](images/tinkercad-circuit.png)
- **Tinkercad Simulation:** [View Simulation Screenshot](images/tinkercad-simulation.png)

🔗 **Live Tinkercad Project:** [Open Simulation](https://www.tinkercad.com/things/eRWRaA1ReUj-verification-of-ohms-law/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard%2Fdesigns%2Fcircuits&sharecode=aWp7hfnE9sbg2C6or22pWZ95aGGk5vTl9dOiShXA06s)

**Simulation setup**

| **Item**   | **Setting**                                           |
| ---------- | ----------------------------------------------------- |
| Platform   | Tinkercad Circuits                                    |
| Board      | Arduino Uno R3 (used only as a 5 V source)            |
| R1         | 330 Ω (set in the resistor's Properties panel)        |
| R2         | 220 Ω (set in the resistor's Properties panel)        |
| Instrument | Multimeter from the Components panel, DC voltage mode |
| Code       | None                                                  |

**Steps**

1. Open Tinkercad Circuits and create a new circuit.
2. Place an Arduino Uno, a breadboard and two resistors; set their values to 330 Ω and 220 Ω.
3. Wire the Arduino 5 V pin to R1, R1 to R2 through the shared breadboard row, and R2 to GND.
4. Add a multimeter and set it to voltage mode.
5. Click **Start Simulation**.
6. Connect the multimeter probes across the 5 V pin and GND, then across R1, then across R2, and record each reading.

**Simulated results**

| **Quantity** | **Theoretical** | **Simulated (Tinkercad)** |
| ------------ | --------------- | ------------------------- |
| V_supply     | 5.00 V          | 5.00 V                    |
| V_R1 (330 Ω) | 3.00 V          | 3.00 V                    |
| V_R2 (220 Ω) | 2.00 V          | 2.00 V                    |

**Why simulate first**

- Confirms the wiring and probe placement before touching hardware.
- Tinkercad uses ideal components, so the simulated readings give a baseline close to the theoretical values. Any extra deviation on the physical build can then be attributed to real-world effects such as supply droop, resistor tolerance and contact resistance.

## Theoretical Calculations

With V_supply = 5 V, R1 = 330 Ω, R2 = 220 Ω:

```text
R_total = 330 + 220            = 550 Ω
I       = 5 / 550              ≈ 9.09 mA
V_R1    = I × R1 = 9.09 mA × 330 Ω ≈ 3.00 V
V_R2    = I × R2 = 9.09 mA × 220 Ω ≈ 2.00 V
```

Check (KVL): 3.00 V + 2.00 V = 5.00 V ✔

## Observations (Physical Build)

| **Quantity** | **Theoretical** | **Observed (DMM)** | **Absolute Error** | **% Error** |
| ------------ | --------------- | ------------------ | ------------------ | ----------- |
| V_supply     | 5.00 V          | 4.80 V             | 0.20 V             | 4.00 %      |
| V_R1 (330 Ω) | 3.00 V          | 2.89 V             | 0.11 V             | 3.67 %      |
| V_R2 (220 Ω) | 2.00 V          | 1.91 V             | 0.09 V             | 4.50 %      |

```text
% Error = |Theoretical − Observed| / Theoretical × 100
```

**Current implied by the observed readings** (I = V / R):

| **Resistor** | **Calculation** | **Implied current** |
| ------------ | --------------- | ------------------- |
| R1 (330 Ω)   | 2.89 V / 330 Ω  | 8.76 mA             |
| R2 (220 Ω)   | 1.91 V / 220 Ω  | 8.68 mA             |
| Theoretical  | 5 V / 550 Ω     | 9.09 mA             |

## Error Analysis

**1. Supply droop is the dominant error source.** The 5 V pin measured 4.80 V. Recomputing the expected values with the *actual* supply gives:

| **Quantity** | **Expected at 4.80 V** | **Observed** | **% Error** |
| ------------ | ---------------------- | ------------ | ----------- |
| I            | 4.80 / 550 = 8.73 mA   | 8.68–8.76 mA | 0.3–0.4 %   |
| V_R1         | 2.88 V                 | 2.89 V       | 0.35 %      |
| V_R2         | 1.92 V                 | 1.91 V       | 0.52 %      |

Once the measured supply is used as the reference, the voltage deviations fall to approximately 0.35–0.52%. Most of the deviation from the original theoretical values therefore comes from the supply being 4.80 V rather than 5.00 V.

**2. Voltage divider ratio.**

| **Resistor** | **Observed share of supply** | **Theoretical share** |
| ------------ | ---------------------------- | --------------------- |
| R1           | 2.89 / 4.80 = 60.2 %         | 60.0 %                |
| R2           | 1.91 / 4.80 = 39.8 %         | 40.0 %                |

The ratio is preserved closely, which confirms that the series divider behaves as Ohm's Law predicts.

**3. KVL check.** V_R1 + V_R2 = 2.89 + 1.91 = 4.80 V, which exactly matches the measured supply voltage of 4.80 V. This verifies Kirchhoff's Voltage Law for the measured circuit.

**4. Other contributing factors.**

- **Resistor tolerance.** Standard carbon-film resistors are commonly ±5 %, which alone can account for the approximately 0.9 % difference between the two implied currents (series current should be identical).
- **Meter loading.** A DMM in voltage mode has a very high but finite input resistance, which slightly loads the circuit.
- **Source regulation.** The Arduino 5 V rail varies with USB supply quality and load.

## Discussion

- The observed readings are consistently **below** theory, which is the signature of a supply that is slightly under 5 V rather than random measurement error.
- Voltage drops are proportional to resistance (R1 > R2, so V_R1 > V_R2), as Ohm's Law predicts.
- The circuit behaves as a series voltage divider within a few percent, which verifies V = I × R and KVL for this setup.

## Limitations and Future Work

- **No direct current measurement.** The readings are voltages only, so current was calculated rather than measured. Measuring it with the DMM in ammeter mode (in series with the circuit) would verify V = I × R directly.
- **Single operating point.** A single supply voltage cannot show linearity. Varying the supply (for example 1 V to 5 V in steps) and plotting V against I would give a straight line with slope R.
- **Measure resistor values.** Reading each resistor with the DMM in ohms mode would remove tolerance as an unknown.
- **Repeat measurements** to estimate reading-to-reading variation.

## Conclusion

The experiment confirms Ohm's Law and Kirchhoff's Voltage Law for a two-resistor series circuit. Observed voltage drops (2.89 V and 1.91 V) deviate from theory (3.00 V and 2.00 V) by 3.67% and 4.50%, respectively. The supply itself measured 4.80 V instead of 5.00 V. When referenced to the measured supply, the deviations fall to 0.35% and 0.52%, showing that the circuit follows Ohm's Law closely. The measured voltage drops also add up exactly to the measured supply voltage, verifying KVL.

---

## License

This project is licensed under the [MIT License](https://github.com/Ojasvi2304/Basic-Circuits/blob/LICENSE).

---

## Author

**Ojasvi Rawat**

Electronics and Communication Engineering
MIT Manipal

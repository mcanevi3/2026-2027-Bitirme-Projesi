# Weight and torque budget (robot vacuum, 2WD, 37D motors)

Status: first draft, 2026-12-21. "Source" column: **page** = seller/datasheet value, **est** = typical value I assumed, **meas** = you weighed it. Replace est values with meas as parts arrive; the totals and the torque check below update by hand.

## 1. Weight list

| Part | Qty | Unit g | Total g | Source |
|---|---|---|---|---|
| DFRobot FIT0186 gearmotor (37D, 43.8:1, encoder) | 2 | 205 | 410 | page |
| 65x27 wheel (hub + rubber) | 2 | 40 | 80 | est |
| 6 mm to 12 mm hex coupler | 2 | 15 | 30 | est |
| 37 mm motor bracket (metal) | 2 | 30 | 60 | est |
| Ball caster (14 mm steel ball) | 1 | 25 | 25 | est |
| 3D-printed base plate (PLA, 4 mm) + shell + dust bin | 1 | 300 | 300 | est |
| 3x 18650 cells + holder + 3S BMS | 1 | 170 | 170 | est |
| ESP32-S3 board | 1 | 15 | 15 | est |
| High-current motor driver module (one per motor) | 2 | 40 | 80 | est (BTS7960 type; a DRV8871 board is about 3 g) |
| 12 V blower fan (5015) | 1 | 30 | 30 | est |
| Side brush motor (N20) + brush | 1 | 15 | 15 | est |
| Sensors and small boards (HC-SR04, MPU6050, INA219, 2x ACS712, TCRT5000, VL53L0X, 2x LM2596, buzzer) | 1 | 55 | 55 | est |
| Wires, connectors, screws, standoffs | 1 | 80 | 80 | est |
| Filter / seals | 1 | 30 | 30 | est |
| **Subtotal** | | | **1380** | |
| **Design mass (+20% margin)** | | | **about 1650** | |

Use 2.0 kg as the worst case below, to cover parts I forgot.

## 2. Torque check per drive wheel (wheel radius 32.5 mm)

Assumptions: mass 2.0 kg, 70% of the weight on the two drive wheels, carpet rolling resistance 0.1, acceleration 0.5 m/s^2, 10 deg ramp, 10 mm door sill.

| Load case | Torque per wheel |
|---|---|
| Rolling on carpet (0.1 x 2 kg x 9.81 / 2 x 0.0325) | about 0.33 kg.cm |
| Acceleration 0.5 m/s^2 | about 0.17 kg.cm |
| 10 deg ramp | about 0.56 kg.cm |
| All three together (worst continuous) | about 1.1 kg.cm |
| 10 mm sill (drive-wheel load x 0.0233 m lever) | about 1.6 kg.cm |

Motor: 18 kg.cm stall, 7 A stall, 0.35 A no-load, so about 2.6 kg.cm per A. At 1.6 kg.cm the current is about 0.35 + 0.6 = about 1 A. Stall torque is about 11x the sill torque. The TT motor (about 0.8 kg.cm stall) cannot do this.

## 3. Open items
- Speed: 251 rpm x 0.065 m x pi = 0.85 m/s free. Plan for 0.3 m/s (88 rpm), cap at 200 rpm in software.
- Driver must survive the 7 A stall, or cut it in software with the ACS712 reading.
- Weigh every real part and replace the est values.

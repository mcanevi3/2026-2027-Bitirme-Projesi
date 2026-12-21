# Drive motor specification (robot vacuum, 2WD)

Status: draft, 2026-12-21. Basis: [agirlik_ve_tork_butcesi.md](agirlik_ve_tork_butcesi.md) (about 1.4 kg design mass, 2.0 kg worst case). Reference motor: DFRobot FIT0186 (GB37Y3530-12V-251R). Any motor that meets the must-haves is acceptable, it does not have to be that one.

## 1. Must have (a motor failing any of these is rejected)

1. **Buyable in Turkey** from a Turkish shop, in stock or with a stated delivery time.
2. **Encoder already attached** to the motor, ready to use. No separate encoder kit or retrofit.
3. **Hall quadrature encoder** with channels A and B, at least 400 counts per output revolution, and ideally able to run on 3.3 V (otherwise a level shifter or divider is needed, see section 4).
4. **12 V nominal**, usable on a 3S Li-ion pack (9 to 12.6 V).
5. **Free speed 120 to 250 rpm at 12 V.** The robot runs at about 90 rpm and the software caps at 200 rpm.
6. **Stall torque at least 8 kg.cm** (needed: about 1.6 kg.cm on a 10 mm sill, with margin).
7. **37 mm diameter, six M3 mounting holes** on a 31 mm circle (15.5 mm between neighbours), so standard 37D brackets fit.
8. **6 mm D-shaft** (flat on the shaft) with at least 12 mm usable length, so standard hubs, hex couplers and wheels fit.
9. **Metal gearbox.**

## 2. Nice to have (lower is better, but not critical)

These save budget and driver size. Meeting the must-haves comes first.

- Stall current **7 A or less.** Lower is better: below about 3 A a small driver may survive a stall.
- Stall torque **not far above 8 kg.cm.** More stall torque only means more stall current.
- Free-run current **0.5 A or less.**
- Free speed closer to 150 to 200 rpm.
- Lower price and lower weight (the reference motor is 205 g).

## 3. Wheel and mounting parts that must be buyable in Turkey

- 37 mm motor bracket, M3, for the six-hole pattern.
- 6 mm D-shaft hub or hex coupler with a bore depth of about 15 mm or less, and a wheel that matches it (65 mm class, 12 mm hex hub if using hex couplers).
- A driver rated for the stall current (5 A or more, or current-limited).
- Prefer the fewest shops (target 3 or fewer).

## 4. Known open points (check before buying)

- **Shaft flat:** the Robotsepeti page says "round" but DFRobot's wiki says D-shaped. Ask the seller to confirm.
- **Encoder supply:** DFRobot lists 5 V. The ESP32-S3 pins accept 3.3 V only, so test the encoder on 3.3 V first. If it does not work, use a divider or level shifter on A and B.
- **Counts per revolution:** the CPR figure may be per channel or total. Verify by turning the wheel by hand 10 turns.
- **Stock and price:** unverified since 2026-12-09, and Robotsepeti lists a 7 to 12 business day supply time for the reference motor.

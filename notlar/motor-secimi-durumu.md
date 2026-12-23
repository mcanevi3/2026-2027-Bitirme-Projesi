---
name: motor-secimi-durumu
description: "Drive-motor upgrade decision for the robot vacuum (replace TT motors) as of 2026-12-21: spec file, lead candidate Samm L-type, open questions, wheel mounting"
metadata:
  node_type: memory
  type: project
  originSessionId: 60c54149-a951-45ab-95cb-4418c80c5503
  modified: 2026-12-21T13:05:36.694Z
---

Goal: replace TT motors with a ready-to-use encoder gearmotor (encoder already attached) plus standard wheel parts, all buyable in Turkey, for PID work. Spec and budget are in `alım/motor_sartnamesi.md` and `alım/agirlik_ve_tork_butcesi.md` (about 1.4 kg design mass, 2.0 kg worst case; 1.6 kg·cm sill torque needed per wheel).

**Decision state (2026-12-21):** lead candidate is the Samm "L tipi" 12 V 240 rpm encoder gearmotor (market.samm.com/l-tipi-enkoderli-metal-disli-dc-motor, 856.90 TL, 39 in stock, stall ≥ 8.5 kg·cm / ≤ 3.5 A, 546 counts per output rev, encoder 3.3/5 V). User asked for the image check: it is a flat L-shaped gearbox plate with four corner M3 holes, NOT a 37D motor, shaft looks round, motor leads seem to share the PH2.0 6-pin encoder connector (about 2 A rating vs 3.5 A stall). Fallbacks: DFRobot FIT0186 at Robotsepeti (7 A stall, D-shaft per DFRobot wiki), Pololu 37D 70:1 (Robocombo/Robotpark).

**Why:** the user wants low speed (max about 200 rpm), enough torque and current margin, a standard wheel/hub, and few shops. Samm does not sell bracket, wheel or a 5 A+ driver in stock.

**How to apply / open questions:** ask Samm for plate size, hole spacing, shaft length and flat, weight. Wheel route: Motorobit 65x27 wheel plus 6 mm brass hex coupler (14 mm across corners = 12 mm hex); Motorobit must confirm the wheel hub. No 3D printer available, so mount the plate with aluminium angle from a hardware shop. Driver must survive stall (L298N marginal). Prices and stock date from 2026-12-21 and go stale quickly.

Related: [[parca-alimi-durumu]], [[donanim-baglantilari]], [[ogretici-calisma-tarzi]]

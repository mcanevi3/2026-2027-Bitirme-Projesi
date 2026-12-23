---
name: donanim-baglantilari
description: "Pin connections, board facts and test status of the robot hardware as of 2026-12-11 (ESP32-S3, LM393, buzzer, L298N + TT motor)"
metadata:
  node_type: memory
  type: project
  originSessionId: ef216c8d-e18d-445b-842a-f0dc1bfd7c20
  modified: 2026-12-10T21:17:38.040Z
---

Hardware state as of 2026-12-11 (user's own wiring, confirmed in photos/messages). Main sketch: `ver1/main/` = `main.ino` + `esp_tools.h/.cpp` (led_write, note, nokia, turkish_march, danger, safe; all take the pin as first argument).

**Board:** Boardoza PULSE S32-S3, ESP32-S3-WROOM-1, chip rev 2, 240 MHz, 4 MB flash, no PSRAM. Arduino-ESP32 core 3.x (ledcAttach API). On-board LED1/LED2 (D5/D6) are NOT usable from code; only the RGB LED on IO3.

| Part | Pin(s) | Notes |
|---|---|---|
| RGB LED (on-board) | IO3 | `led_write(pin,r,g,b)` |
| LM393 slot sensor (Amazon B0HDZRKRTZ) | DO → IO42, VCC → 3V3 | 20-slot disk, single channel (no direction); `INPUT_PULLUP` |
| MH-FMD buzzer | I/O → IO41, VCC → 3V3 | Active-LOW: HIGH = silent; passive type, uses `tone()` |
| L298N INA | IO48 (yellow wire) | const `MOTOR_YELLOW_INA` |
| L298N INB | IO47 (blue wire) | const `MOTOR_BLUE_INB` |
| OLED 0.91" SSD1306 128x32 | SDA_PIN=1, SCL_PIN=2 as of 2026-12-12 (old 47/48 conflict with motor resolved) | Adafruit_SSD1306 display(128,32,&Wire); Wire.begin(SDA,SCL) then display.begin(SSD1306_SWITCHCAPVCC,0x3C,true,false). User saw random pixels — pin conflict is the prime suspect; also check 128x64, I2C 100 kHz |
| PWM | 1000 Hz, 8 bit | `PWM_FREQ`, `PWM_BITS` |

**L298N board:** screw labels are per-screw (OUTA+OUTB = one block/channel, OUTC+OUTD = other); power block VCC / GND / +5 (+5 is an output, leave empty). TT gear motor across the left block (OUTA/OUTB). Battery: 4×AA holder (6 V), but last photo had only 2 cells in — must fill all 4. ENA/ENB jumper caps stay on.

**Status 2026-12-11 (end of session):** repo committed+pushed by user (main == origin/main, last commit 8367c80). main.ino has `unsigned int pulse_count` shown on OLED; it is incremented in loop() on every pass while the sensor reads HIGH, so it counts loop iterations, not slot edges — next step: count only on LOW→HIGH change (edge detection), later via attachInterrupt with volatile + noInterrupts copy. Display redraws every 10 ms loop — advised millis() throttle (~100 ms) or redraw on change.

**Open items / next session:**
- Resolve OLED/motor pin conflict on 47/48 (display → IO39/IO40), confirm address with WireScan.
- Confirm ESP32 GND → L298N GND wire exists (blue turned out to be INB, so ground was not visible).
- Motor wires were push-fitted dupont plugs on the screw terminal and hooked on motor tabs — need bare wire clamped / soldered.
- Current motor test: in setup, INA duty 100 for 2 s then stop. Advised (not yet done): move ledcAttach + write 0 to top of setup; then find minimum start duty (step +10 every 2 s, expect ~100–160/255), try kick-start and 300 Hz PWM.
- Later: interrupt pulse counting on IO42, speed control with encoder, MATLAB bridge (plan: binary packets over USB serial, UDP for wireless; control loop stays on ESP32).

Related: [[parca-alimi-durumu]], [[ogretici-calisma-tarzi]]

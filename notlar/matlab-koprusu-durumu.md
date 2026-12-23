---
name: matlab-koprusu-durumu
description: "State of the ESP32 → MATLAB data bridge (USB serial + WiFi UDP) as of 2026-12-13, with open items"
metadata:
  node_type: memory
  type: project
  originSessionId: 6fafb650-d55c-4724-9a9d-0d5f8d2efa47
  modified: 2026-12-21T13:06:59.064Z
---

ESP32 → MATLAB bridge, state at end of session 2026-12-13 (all committed + pushed by user, HEAD dcdeb5c on origin/main).

**Goal:** stream encoder count, later all GPIO/PWM, into MATLAB arrays for analysis/system ID/controller design; later Simulink (Serial Receive block with fixed binary packet). Control loop stays on the ESP32; MATLAB = logging/analysis. Planned order: CSV text → binary packet (header AA 55, seq, t_us, count, gpio, pwm, checksum) → commands MATLAB→ESP (PWM, step test) → tfest/pidTune → Simulink.

**USB path (works):** `ver1/main/main.ino` sends `"%lu:%u\r\n"` (millis:pulse_count). `ver1/test_usb_serial.m`: port check with serialportlist/ismember, serialport 115200, CR/LF terminator, flush + discard first line, preallocated t/count, line-handle live plot with `drawnow limitrate`, saves `data_usb_serial.mat`.

**WiFi path (in progress):** `ver1/main_wifi/main_wifi.ino` — softAP "Vacuum Cleaner" (ESP 192.168.4.1), WiFiUDP broadcast to 192.168.4.255:5005, send now moved outside the sensor `if` (every loop). `ver1/test_wifi_udp.m` — `udpport("byte","LocalPort",5005)`, otherwise same as USB script.

**Open items:**
- MATLAB got readline timeout → `[]` → sscanf crash ("First argument must be a text scalar"), port left open. Advised: time-based `while toc<tduration` with own k + trim, `isempty(line)` → break, `s.Timeout=2`, Esc/Stop flag via figure KeyPressFcn + drawnow.
- Mac's en0 was 192.168.1.54 (home WiFi), not on ESP AP — must join "Vacuum Cleaner" and verify 192.168.4.x; macOS firewall must allow MATLAB.
- ESP client-count beep logic still wrong (pointless ++/--, prev updated only on increase → no reconnect beep; no danger() on disconnect). Correct: compare, safe/danger, always prev=count.
- Encoder counting still level-based (not edges) and OLED redraw blocking ~50 ms — see [[donanim-baglantilari]].
- Velocity resolution note: 20 slots × ~3 rev/s ≈ 65 pulses/s → use CHANGE edges and/or period measurement.

**2026-12-21 update (ver2, committed 3795b2b "robot süpürgenin ilk hareketi"):** `ver2/main_wifi/main_wifi.ino` has two LM393 encoders (IO41 L, IO42 R) counted by interrupts (RISING, 1 ms debounce, volatile counters), buzzer IO40, motors L: INA IO48 / INB IO47, R: IND IO45 / INC IO46 (IO45/46 are strapping pins), UDP packet `millis:count_l:count_r`. `ver2/test_wifi_udp.m` waits for data, records until 4 s idle, saves `data_wifi_udp_<time>.mat` (t, count_l, count_r). Still open: move is a blocking `delay(2000)` fired on Wi-Fi client join (no data during the move); plan is a non-blocking millis() step started by a MATLAB UDP command on port 5006.

**OTA idea (2026-12-21, not implemented):** user asked about flashing over Wi-Fi. Answer: yes, ArduinoOTA works on the ESP32-S3. First upload stays by USB; the laptop must join the "Vacuum Cleaner" AP (ESP at 192.168.4.1, no internet meanwhile); needs an OTA partition scheme (4 MB flash default is fine); `ArduinoOTA.handle()` must run often, so the blocking `delay(2000)` move and melody must go first; set a password; keep motors off during upload. Planned together with the non-blocking move.

Related: [[ogretici-calisma-tarzi]], [[donanim-baglantilari]], [[motor-secimi-durumu]]

---
name: ver4-uzaktan-kumanda-durumu
description: "State of OTA flashing (ota.py), ver3/ver4 sketches and the Python tkinter remote widget as of 2026-12-21, protocol and open items"
metadata:
  node_type: memory
  type: project
  originSessionId: 60c54149-a951-45ab-95cb-4418c80c5503
  modified: 2026-12-21T16:38:55.473Z
---

State at end of session 2026-12-21. Committed locally as 31726a4 on main (NOT pushed; user usually pushes themselves).

**ota.py (repo root):** single stdlib Python file, builds with the arduino-cli bundled in the Arduino IDE (found on PATH or in the IDE install folders) and uploads over Wi-Fi to 192.168.4.1:3232, password `vacuum12`. FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,FlashSize=4M,PartitionScheme=default,PSRAM=disabled` (read from the IDE's build cache). Options: sketch folder, `--last`, `--bin`, `--compile-only`, `--ip`, `--password`, `--cli`. Builds go to git-ignored `build/` (`build/last_firmware.bin`). Default sketch = newest `ver*/`. Upload itself is untested against the real robot. README has Turkish usage. First flash of an OTA sketch must be by USB; later sketches must keep ArduinoOTA.begin()/handle().

**ver3/main_wifi:** ver2 + ArduinoOTA (hostname vacuum-cleaner), user changed motor functions (forward/back) and `HARD_SPEED_LIMIT 180`.

**ver4:** `main_wifi/main_wifi.ino` + `robot_remote.py` (tkinter + stdlib, one file) + `plot_encoders.m`. Protocol: widget -> robot UDP 5006 text lines `D,l,r` (-100..100 % of HARD_SPEED_LIMIT, resent every 50 ms), `C,r,g,b`, `B,n` (1 safe, 2 warning/danger, 3 nokia, 4 turkish march; ESP stops motors, plays blocking, flushes queued packets). Deadman 250 ms on the ESP. Robot -> widget UDP 5005 unicast to the command sender, CSV `seq,ms,count_l,count_r,pwm_l,pwm_r,r,g,b` at 100 Hz. Widget: arrow keys/buttons, Space stop, keys 1-4 buzzer, r g b c p w o LED mirror, Enter = record to `ver4/logs/encoders_<time>.csv` (columns t_s,seq,ms,count_l,count_r,pwm_l,pwm_r), MATLAB loads with readtable. User already made a real 11.85 s recording with 0 lost packets, committed.

**Open items:** `pip3 install tk` installed the wrong package (TensorKit); tkinter missing on Homebrew Python 3.13 -> `pip3 uninstall tk` + `brew install python-tk@3.13` (user later seemed able to run the widget, recheck). Live plot in widget is the next iteration. Encoders are single-channel (no direction). IO45/IO46 motor pins are strapping pins. Port 5005 is used by the widget, so close any MATLAB capture first.

Related: [[matlab-koprusu-durumu]], [[donanim-baglantilari]], [[motor-secimi-durumu]], [[ogretici-calisma-tarzi]]

**Update 2026-12-21 (later): encoder analysis in `ver4/plot_encoders.m`** (user's own edits, committed by them as 28912a7). Pipeline: theta = counts*2*pi/CPR (CPR=20, TT motor + yellow wheel, r=0.0325 m); speed w = diff(theta)./diff(t) then movmean(25), plotted at t_mid; v = mean of wheel speeds; yaw rate = (v_right-v_left)/wheel_distance, theta_yaw = cumtrapz*180/pi (deg); vx,vy = v.*cosd/sind(theta_yaw), position = cumtrapz(vx/vy), plot x-y with axis equal. Not yet fixed in the file: `v*cosd(...)` needs `.*`; `wheel_distance = 10*0.0325` (0.325 m) looks like a placeholder, a TT platform is ~0.13-0.15 m, must be measured; r and CPR=20 unverified (turn wheel one turn by hand, calipers). Encoders have no direction: advised applying sign of logged pwm_l/pwm_r (log already holds signed duty) to the speeds, keeping the last non-zero sign while coasting; weak for reversals.
**System identification plan (discussed, not started):** two SISO models duty -> wheel speed, first order K/(tau s+1) per motor (or fit theta directly with an integrator to avoid differentiating); input = logged pwm columns; experiment = hold Up arrow 2-3 s steps, forward only, repeat at several duty levels, same battery charge, on the floor; resample to uniform Ts (lsim needs evenly spaced time; plain diff does not); handle dead zone; validate on a separate recording; then pidtune at 100 Hz. Whether the System Identification Toolbox is available was not answered.

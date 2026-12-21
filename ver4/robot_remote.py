#!/usr/bin/env python3
"""
Robot remote (demo): one file, tkinter + standard library only.

  Arrow keys   drive (hold = move, release = stop)     Space  stop
  1 2 3 4      buzzer: safe, warning, Nokia, Turkish march
  r g b c p w o   LED colour: red, green, blue, cyan, purple, white, off
  Enter        start / stop recording the encoder data to a CSV file in logs/

Join the "Vacuum Cleaner" Wi-Fi first, then:  python robot_remote.py
The widget sends commands to the robot (UDP port 5006) and shows the encoder
data it sends back (UDP port 5005). The speed limit itself lives in the ESP32.

Recorded files load in MATLAB with:
    T = readtable("logs/encoders_20261221_153000.csv");
    plot(T.t_s, T.count_l, T.t_s, T.count_r); xlabel("t [s]"); legend("left", "right")
Columns: t_s (seconds since the recording started), seq (packet number, gaps = lost
packets), ms (robot clock), count_l, count_r (encoder counts), pwm_l, pwm_r (applied duty).
"""

import csv
import socket
import time
import tkinter as tk
from pathlib import Path

ROBOT_IP = "192.168.4.1"
CMD_PORT = 5006      # widget -> robot
DATA_PORT = 5005     # robot  -> widget
SPEED = 100          # percent of the ESP32's HARD_SPEED_LIMIT used when driving
SEND_MS = 50         # the drive command is repeated this often (it is also the heartbeat)

LOG_DIR = Path(__file__).resolve().parent / "logs"   # recordings are saved here

BRIGHT = 40          # LED brightness sent to the robot (0..255)

# key -> (label, (r, g, b))
LEDS = {
    "r": ("Red",    (BRIGHT, 0, 0)),
    "g": ("Green",  (0, BRIGHT, 0)),
    "b": ("Blue",   (0, 0, BRIGHT)),
    "c": ("Cyan",   (0, BRIGHT, BRIGHT)),
    "p": ("Purple", (BRIGHT, 0, BRIGHT)),
    "w": ("White",  (BRIGHT, BRIGHT, BRIGHT)),
    "o": ("Off",    (0, 0, 0)),
}

# key -> (label, number the robot understands, seconds it takes to play)
BUZZERS = {
    "1": ("Safe",           1, 0.7),
    "2": ("Warning",        2, 1.0),
    "3": ("Nokia",          3, 3.0),
    "4": ("Turkish march",  4, 6.7),
}


def drive_command(pressed, speed):
    """Arrow keys held right now -> (left, right) in percent, -100..100."""
    forward = ("Up" in pressed) - ("Down" in pressed)      # +1, 0 or -1
    turn = ("Right" in pressed) - ("Left" in pressed)
    if forward == 0:                                       # only left/right: spin in place
        return turn * speed, -turn * speed
    left = right = forward * speed
    if turn > 0:
        right = forward * speed // 2                       # turning right: right wheel slower
    if turn < 0:
        left = forward * speed // 2                        # turning left: left wheel slower
    return left, right


def parse_data(text):
    """'seq,ms,count_l,count_r,pwm_l,pwm_r,r,g,b' -> list of 9 ints, or None if damaged."""
    try:
        values = [int(x) for x in text.strip().split(",")]
    except ValueError:
        return None
    return values if len(values) == 9 else None


class RobotRemote:
    def __init__(self, root):
        self.root = root
        self.pressed = set()        # arrow keys held right now
        self.busy_until = 0.0       # while a melody plays the robot cannot be driven
        self.last_rx = 0.0          # when the last data packet arrived
        self.data = [0] * 9         # latest data packet
        self.rate_ref = None        # (ms, count_l, count_r) used to compute counts per second
        self.rate_l = 0.0
        self.rate_r = 0.0
        self.rec_file = None        # open CSV file while recording, else None
        self.rec_writer = None
        self.rec_ms0 = None         # robot time of the first recorded sample
        self.rec_count = 0
        self.rec_name = ""
        self.rec_message = "Not recording"

        self.tx = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.rx = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.rx.bind(("", DATA_PORT))          # fails if another program already listens on 5005
        self.rx.setblocking(False)

        self.build_window()
        root.bind("<KeyPress>", self.on_key_press)
        root.bind("<KeyRelease>", self.on_key_release)
        root.bind("<FocusOut>", lambda e: self.pressed.clear())   # lost focus: no stuck keys
        root.protocol("WM_DELETE_WINDOW", self.close)
        root.focus_force()

        self.send_loop()
        self.receive_loop()

    # ------------------------------------------------------------ window
    def build_window(self):
        self.root.title("Vacuum Cleaner Remote")
        pad = {"padx": 8, "pady": 4}

        self.status = tk.Label(self.root, text="", font=("Helvetica", 12, "bold"))
        self.status.grid(row=0, column=0, columnspan=2, **pad)

        # LED mirror: shows the colour the ESP32 reports for its pin 3 LED
        led_box = tk.Frame(self.root)
        led_box.grid(row=1, column=0, columnspan=2, **pad)
        tk.Label(led_box, text="Robot LED:").pack(side="left")
        self.led = tk.Canvas(led_box, width=40, height=40, highlightthickness=0)
        self.led_circle = self.led.create_oval(4, 4, 36, 36, fill="#222222", outline="black")
        self.led.pack(side="left", padx=6)

        self.info = tk.Label(self.root, text="", font=("Courier", 12), justify="left")
        self.info.grid(row=2, column=0, columnspan=2, **pad)

        # arrow pad: pressing and holding a button works like holding the key
        pad_frame = tk.LabelFrame(self.root, text="Drive (arrow keys)")
        pad_frame.grid(row=3, column=0, columnspan=2, **pad)
        for key, text, row, col in [("Up", "^", 0, 1), ("Left", "<", 1, 0),
                                    ("Down", "v", 1, 1), ("Right", ">", 1, 2)]:
            b = tk.Button(pad_frame, text=text, width=4, height=2)
            b.grid(row=row, column=col, padx=2, pady=2)
            b.bind("<ButtonPress-1>", lambda e, k=key: self.pressed.add(k))
            b.bind("<ButtonRelease-1>", lambda e, k=key: self.pressed.discard(k))
        tk.Button(pad_frame, text="STOP (space)", command=self.pressed.clear).grid(
            row=2, column=0, columnspan=3, sticky="we", pady=4)

        buzzer_frame = tk.LabelFrame(self.root, text="Buzzer (keys 1-4)")
        buzzer_frame.grid(row=4, column=0, **pad, sticky="n")
        for key, (label, number, seconds) in BUZZERS.items():
            tk.Button(buzzer_frame, text=f"{key}  {label}", width=16,
                      command=lambda k=key: self.play_buzzer(k)).pack(pady=2)

        rec_frame = tk.LabelFrame(self.root, text="Recording (Enter)")
        rec_frame.grid(row=5, column=0, columnspan=2, **pad, sticky="we")
        self.rec_button = tk.Button(rec_frame, text="Start recording", command=self.toggle_recording)
        self.rec_button.pack(side="left", padx=6, pady=4)
        self.rec_label = tk.Label(rec_frame, text="", anchor="w")
        self.rec_label.pack(side="left", padx=6)

        led_frame = tk.LabelFrame(self.root, text="LED colour (keys r g b c p w o)")
        led_frame.grid(row=4, column=1, **pad, sticky="n")
        for key, (label, rgb) in LEDS.items():
            tk.Button(led_frame, text=f"{key}  {label}", width=12,
                      command=lambda k=key: self.set_led(k)).pack(pady=1)

    # ------------------------------------------------------------ keys
    def on_key_press(self, event):
        key = event.keysym
        if key in ("Up", "Down", "Left", "Right"):
            self.pressed.add(key)
        elif key == "space":
            self.pressed.clear()
        elif key in ("Return", "KP_Enter"):
            self.toggle_recording()
        elif key in BUZZERS:
            self.play_buzzer(key)
        elif key.lower() in LEDS:
            self.set_led(key.lower())

    def on_key_release(self, event):
        self.pressed.discard(event.keysym)

    # ------------------------------------------------------------ commands
    def send(self, text):
        try:
            self.tx.sendto((text + "\n").encode(), (ROBOT_IP, CMD_PORT))
        except OSError:
            pass            # not on the robot's Wi-Fi: the status line says "no data"

    def send_loop(self):
        """Every SEND_MS: tell the robot what the keys say. Silence makes the robot stop."""
        if time.time() >= self.busy_until:
            left, right = drive_command(self.pressed, SPEED)
            self.send(f"D,{left},{right}")
        self.root.after(SEND_MS, self.send_loop)

    def play_buzzer(self, key):
        if time.time() < self.busy_until:
            return                                   # already playing, ignore key repeat
        label, number, seconds = BUZZERS[key]
        self.pressed.clear()
        self.send(f"B,{number}")                     # the robot stops the motors, then plays
        self.busy_until = time.time() + seconds + 0.5

    def set_led(self, key):
        r, g, b = LEDS[key][1]
        self.send(f"C,{r},{g},{b}")

    # ------------------------------------------------------------ data from the robot
    def receive_loop(self):
        try:
            while True:                              # read everything that arrived
                packet, _ = self.rx.recvfrom(256)
                values = parse_data(packet.decode(errors="ignore"))
                if values:
                    self.data = values
                    self.last_rx = time.time()
                    self.record(values)
        except OSError:
            pass                                     # nothing more to read
        self.update_display()
        self.root.after(20, self.receive_loop)

    def update_display(self):
        seq, ms, count_l, count_r, pwm_l, pwm_r, r, g, b = self.data

        # counts per second, measured over about 250 ms of robot time
        if self.rate_ref is None:
            self.rate_ref = (ms, count_l, count_r)
        elif ms - self.rate_ref[0] >= 250:
            dt = (ms - self.rate_ref[0]) / 1000.0
            self.rate_l = (count_l - self.rate_ref[1]) / dt
            self.rate_r = (count_r - self.rate_ref[2]) / dt
            self.rate_ref = (ms, count_l, count_r)

        now = time.time()
        if now < self.busy_until:
            self.status.config(text="Buzzer playing... (driving paused)", fg="#b36b00")
        elif now - self.last_rx < 0.5:
            self.status.config(text="Connected", fg="#1a7f1a")
        else:
            self.status.config(text="No data from robot (join the Vacuum Cleaner Wi-Fi)", fg="#b00020")

        if self.rec_file:
            self.rec_label.config(text=f"REC {self.rec_count} samples  logs/{self.rec_name}", fg="#b00020")
        else:
            self.rec_label.config(text=self.rec_message, fg="black")

        self.info.config(text=(
            f"Left : {count_l:8d} counts  {self.rate_l:6.1f}/s  pwm {pwm_l:4d}\n"
            f"Right: {count_r:8d} counts  {self.rate_r:6.1f}/s  pwm {pwm_r:4d}"))

        # the LED sends 40 for "on": scale it up so the circle looks bright
        colour = "#{:02x}{:02x}{:02x}".format(min(255, r * 6), min(255, g * 6), min(255, b * 6))
        self.led.itemconfig(self.led_circle, fill=colour if (r or g or b) else "#222222")

    # ------------------------------------------------------------ recording
    def toggle_recording(self):
        if self.rec_file:
            self.stop_recording()
        else:
            self.start_recording()

    def start_recording(self):
        LOG_DIR.mkdir(exist_ok=True)
        self.rec_name = time.strftime("encoders_%Y%m%d_%H%M%S.csv")
        self.rec_file = open(LOG_DIR / self.rec_name, "w", newline="")
        self.rec_writer = csv.writer(self.rec_file)
        self.rec_writer.writerow(["t_s", "seq", "ms", "count_l", "count_r", "pwm_l", "pwm_r"])
        self.rec_ms0 = None
        self.rec_count = 0
        self.rec_button.config(text="Stop recording")

    def stop_recording(self):
        self.rec_file.close()
        self.rec_file = None
        self.rec_writer = None
        self.rec_message = f"Saved {self.rec_count} samples to logs/{self.rec_name}"
        self.rec_button.config(text="Start recording")

    def record(self, values):
        """Called for every packet that arrives; writes one CSV row while recording."""
        if not self.rec_file:
            return
        seq, ms, count_l, count_r, pwm_l, pwm_r = values[:6]
        if self.rec_ms0 is None:
            self.rec_ms0 = ms
        self.rec_writer.writerow([f"{(ms - self.rec_ms0) / 1000.0:.3f}", seq, ms,
                                  count_l, count_r, pwm_l, pwm_r])
        self.rec_count += 1
        if self.rec_count % 100 == 0:
            self.rec_file.flush()                    # at most about 1 s lost if the program dies

    def close(self):
        if self.rec_file:
            self.stop_recording()
        for _ in range(3):
            self.send("D,0,0")                       # leave the robot stopped
        self.root.destroy()


if __name__ == "__main__":
    window = tk.Tk()
    RobotRemote(window)
    window.mainloop()

#!/usr/bin/env python3
"""
ota.py - build a sketch and upload it to the robot over Wi-Fi (no Arduino IDE window).

Single file, Python standard library only, works on macOS and Windows (and Linux).

Typical use (laptop joined to the "Vacuum Cleaner" Wi-Fi):
    python ota.py                      build + upload the newest ver*/main_wifi sketch
    python ota.py ver3/main_wifi       build + upload a specific sketch folder
    python ota.py --last               upload the last built firmware, no build
    python ota.py --bin firmware.bin   upload an already built .bin, no build
    python ota.py --compile-only       only check that the sketch compiles

On Windows use "py ota.py" if "python" is not found.

Building uses arduino-cli. The script finds it on PATH or inside an installed
Arduino IDE 2.x (which ships it). The upload part is a re-implementation of the
OTA protocol of the Arduino-ESP32 tool espota.py, written from its behaviour.
"""

import argparse
import hashlib
import os
import random
import re
import shutil
import socket
import subprocess
import sys
from pathlib import Path

# ---------------------------------------------------------------- settings
ROBOT_IP = "192.168.4.1"      # ESP32 in access-point mode
OTA_PORT = 3232               # ArduinoOTA default
OTA_PASSWORD = "vacuum12"     # must match OTA_PASS in the sketch
# Same board settings as the Arduino IDE (ESP32S3 Dev Module, 4 MB flash, no PSRAM)
FQBN = ("esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,FlashSize=4M,"
        "PartitionScheme=default,PSRAM=disabled")

REPO = Path(__file__).resolve().parent
BUILD_ROOT = REPO / "build"                  # git-ignored; one sub-folder per sketch, reused so rebuilds are fast
LAST_FIRMWARE = BUILD_ROOT / "last_firmware.bin"  # copy of the most recent successful build

CMD_FLASH = 0
CMD_AUTH = 200


class OtaError(Exception):
    pass


# ---------------------------------------------------------------- build
def newest_sketch():
    """Pick the ver*/<folder> sketch with the highest ver number."""
    found = []
    for ino in REPO.glob("ver*/*/*.ino"):
        m = re.fullmatch(r"ver(\d+)", ino.parent.parent.name)
        if m and ino.stem == ino.parent.name:
            found.append((int(m.group(1)), ino.parent))
    if not found:
        raise OtaError("No sketch found (expected ver*/<name>/<name>.ino). Pass a folder.")
    return max(found)[1]


def find_cli(explicit):
    if explicit:
        return explicit
    on_path = shutil.which("arduino-cli")
    if on_path:
        return on_path
    tail = Path("resources/app/lib/backend/resources")
    candidates = [
        Path("/Applications/Arduino IDE.app/Contents") / tail / "arduino-cli",
        Path(os.environ.get("LOCALAPPDATA", "")) / "Programs/Arduino IDE" / tail / "arduino-cli.exe",
        Path(os.environ.get("ProgramFiles", "")) / "Arduino IDE" / tail / "arduino-cli.exe",
        Path("/opt/arduino-ide") / tail / "arduino-cli",
    ]
    for c in candidates:
        if c.is_file():
            return str(c)
    raise OtaError("arduino-cli not found. Install the Arduino IDE 2.x, or pass --cli <path>, "
                   "or build in the IDE and pass the .bin with --bin.")


def build(sketch, cli, fqbn):
    print(f"Building {sketch} ...", flush=True)
    build_dir = BUILD_ROOT / f"{sketch.parent.name}_{sketch.name}"   # e.g. build/ver3_main_wifi
    build_dir.mkdir(parents=True, exist_ok=True)
    cmd = [cli, "compile", "--fqbn", fqbn, "--build-path", str(build_dir), str(sketch)]
    if subprocess.run(cmd).returncode != 0:
        raise OtaError("Build failed, see the compiler messages above.")
    bin_path = build_dir / f"{sketch.name}.ino.bin"
    if not bin_path.is_file():
        raise OtaError(f"Build finished but {bin_path} is missing.")
    shutil.copyfile(bin_path, LAST_FIRMWARE)      # keep it, so --last can re-upload without building
    return bin_path


# ---------------------------------------------------------------- OTA upload
def _md5(text):
    return hashlib.md5(text.encode()).hexdigest()


def _sha256(text):
    return hashlib.sha256(text.encode()).hexdigest()


def _invite(ip, port, message, timeout, tries=10):
    """Send the UDP invitation until the robot answers. Returns its answer text."""
    for _ in range(tries):
        sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        sock.settimeout(timeout)
        try:
            sock.sendto(message.encode(), (ip, port))
            return sock.recv(69).decode()
        except socket.timeout:
            print(".", end="", flush=True)
        except OSError as e:
            raise OtaError(f"Cannot reach {ip}: {e}. Is this computer on the 'Vacuum Cleaner' Wi-Fi?")
        finally:
            sock.close()
    raise OtaError(f"No answer from {ip}:{port}. Check the Wi-Fi, that the sketch has ArduinoOTA, "
                   "and that the firewall allows Python.")


def _authenticate(ip, port, password, nonce, size, file_md5, name, old_protocol, md5_password):
    cnonce_text = f"{name}{size}{file_md5}{ip}"
    if old_protocol:                       # devices with a core older than 3.3.1
        cnonce = _md5(cnonce_text)
        response = _md5(f"{_md5(password)}:{nonce}:{cnonce}")
        reply_len = 32
    else:                                  # PBKDF2-HMAC-SHA256 protocol
        cnonce = _sha256(cnonce_text)
        pw_hash = _md5(password) if md5_password else _sha256(password)
        key = hashlib.pbkdf2_hmac("sha256", pw_hash.encode(), f"{nonce}:{cnonce}".encode(), 10000).hex()
        response = _sha256(f"{key}:{nonce}:{cnonce}")
        reply_len = 64
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.settimeout(10)
    try:
        sock.sendto(f"{CMD_AUTH} {cnonce} {response}\n".encode(), (ip, port))
        return sock.recv(reply_len).decode() == "OK"
    except OSError:
        return False
    finally:
        sock.close()


def _progress(done, total):
    width = 40
    filled = int(width * done / total)
    print(f"\rUploading [{'=' * filled}{' ' * (width - filled)}] {100 * done // total}%",
          end="", flush=True)


def upload(bin_path, ip, port, password):
    data = Path(bin_path).read_bytes()
    size, file_md5 = len(data), hashlib.md5(data).hexdigest()

    # The robot connects back to us over TCP to receive the file.
    server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    host_port = random.randint(10000, 60000)
    server.bind(("0.0.0.0", host_port))
    server.listen(1)
    conn = None
    try:
        message = f"{CMD_FLASH} {host_port} {size} {file_md5}\n"
        print(f"Sending invitation to {ip} ", end="", flush=True)
        answer = _invite(ip, port, message, timeout=3)
        print()

        if answer != "OK":
            if not answer.startswith("AUTH"):
                raise OtaError(f"Unexpected answer from the robot: {answer!r}")
            nonce = answer.split()[1]
            print("Authenticating ... ", end="", flush=True)
            name = Path(bin_path).name
            if len(nonce) == 32:
                ok = _authenticate(ip, port, password, nonce, size, file_md5, name, True, True)
            else:
                ok = _authenticate(ip, port, password, nonce, size, file_md5, name, False, False)
                if not ok:                 # device may hold an MD5 password hash: new invite, retry
                    answer = _invite(ip, port, message, timeout=3)
                    if not answer.startswith("AUTH"):
                        raise OtaError(f"Unexpected answer from the robot: {answer!r}")
                    ok = _authenticate(ip, port, password, answer.split()[1], size, file_md5,
                                       name, False, True)
            if not ok:
                raise OtaError("Authentication failed. Check the password (OTA_PASS in the sketch).")
            print("OK")

        server.settimeout(10)
        try:
            conn, _ = server.accept()
        except socket.timeout:
            raise OtaError("The robot did not connect back. Check the firewall for Python.")
        conn.settimeout(10)

        got_ok = False
        sent = 0
        for start in range(0, size, 1024):
            chunk = data[start:start + 1024]
            conn.sendall(chunk)
            got_ok = "OK" in conn.recv(10).decode(errors="ignore")
            sent += len(chunk)
            _progress(sent, size)
        print()

        if not got_ok:                     # wait for the final result
            conn.settimeout(30)
            for _ in range(10):
                try:
                    if "OK" in conn.recv(32).decode(errors="ignore"):
                        got_ok = True
                        break
                except socket.timeout:
                    continue
        if not got_ok:
            raise OtaError("The robot did not confirm the upload.")
    except (OSError, socket.timeout) as e:
        raise OtaError(f"Upload failed: {e}")
    finally:
        if conn:
            conn.close()
        server.close()


# ---------------------------------------------------------------- main
def main():
    ap = argparse.ArgumentParser(description="Build a sketch and upload it over Wi-Fi (OTA).")
    ap.add_argument("sketch", nargs="?", help="sketch folder (default: newest ver*/ sketch)")
    ap.add_argument("--last", action="store_true",
                    help="upload build/last_firmware.bin (the last successful build) and skip the build")
    ap.add_argument("--bin", help="upload this .bin and skip the build")
    ap.add_argument("--compile-only", action="store_true", help="build, do not upload")
    ap.add_argument("--ip", default=ROBOT_IP)
    ap.add_argument("--port", type=int, default=OTA_PORT)
    ap.add_argument("--password", default=os.environ.get("OTA_PASSWORD", OTA_PASSWORD))
    ap.add_argument("--cli", help="path to arduino-cli")
    ap.add_argument("--fqbn", default=FQBN, help="board settings for the build")
    args = ap.parse_args()

    try:
        if args.last:
            bin_path = LAST_FIRMWARE
            if not bin_path.is_file():
                raise OtaError("No previous build found. Run once without --last.")
        elif args.bin:
            bin_path = Path(args.bin)
            if not bin_path.is_file():
                raise OtaError(f"File not found: {bin_path}")
        else:
            sketch = Path(args.sketch).resolve() if args.sketch else newest_sketch()
            bin_path = build(sketch, find_cli(args.cli), args.fqbn)
        print(f"Firmware: {bin_path} ({bin_path.stat().st_size // 1024} KB)")
        if args.compile_only:
            return 0
        upload(bin_path, args.ip, args.port, args.password)
        print("Done. The robot reboots now; the Wi-Fi drops for a few seconds, then comes back.")
        return 0
    except OtaError as e:
        print(f"\nERROR: {e}", file=sys.stderr)
        return 1
    except KeyboardInterrupt:
        print("\nCancelled.", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())

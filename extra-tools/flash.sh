#!/bin/bash
# Firmware download wrapper for LalandeOS / Metalio E-Ink 4 (ESP32-S3).
# Usage: extra-tools/flash.sh [PORT] [BUILD_DIR]
#   PORT defaults to $PORT or /dev/ttyACM0. BUILD_DIR defaults to ./build.
# NEVER hand-type flash offsets: this script reads build/flasher_args.json
# (written by idf.py build) or uses idf.py flash, which does the same.
# See OPERATIONS.md before the first flash over stock firmware.
set -euo pipefail
PORT="${1:-${PORT:-/dev/ttyACM0}}"
BUILD_DIR="${2:-./build}"
if [ ! -e "$PORT" ]; then
  echo "ERROR: port $PORT not found. Run extra-tools/check-device.sh first." >&2
  exit 1
fi
if [ ! -d "$BUILD_DIR" ]; then
  echo "ERROR: build dir $BUILD_DIR not found. Run 'idf.py build' first." >&2
  exit 1
fi
if command -v idf.py >/dev/null 2>&1; then
  echo "Flashing via idf.py (offsets from $BUILD_DIR/flasher_args.json)..."
  exec idf.py -p "$PORT" flash
fi
# Fallback: esptool with the exact args from flasher_args.json.
if [ ! -f "$BUILD_DIR/flasher_args.json" ]; then
  echo "ERROR: idf.py not on PATH and $BUILD_DIR/flasher_args.json missing." >&2
  echo "Activate ESP-IDF (source /opt/esp-idf/export.sh) and retry." >&2
  exit 1
fi
echo "idf.py not found; flashing via esptool.py + flasher_args.json..."
python3 - "$PORT" "$BUILD_DIR" <<'PY'
import json, subprocess, sys
port, build = sys.argv[1], sys.argv[2]
args = json.load(open(f"{build}/flasher_args.json"))
# flasher_args.json: {"flash_files": {"0x0": "bootloader.bin", ...}, ...}
# Paths in it are relative to the build dir in IDF 5.x; resolve them.
cmd = ["esptool.py", "--chip", "esp32s3", "--port", port, "--baud", "460800",
       "write_flash", "--flash_mode", "dio", "--flash_size", "16MB"]
import os
for off, f in args["flash_files"].items():
    path = f if os.path.isabs(f) else os.path.join(build, f)
    cmd += [off, path]
print(" ".join(cmd))
subprocess.run(cmd, check=True)
PY

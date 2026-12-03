#!/bin/bash
# Pre-flash device check. All three checks should pass before flashing.
# Usage: extra-tools/check-device.sh [PORT]
set -u
PORT="${1:-${PORT:-/dev/ttyACM0}}"
echo "== lsusb (look for Espressif 303a) =="
lsusb | grep -i -E "303a|10c4|1a86" || echo "(no Espressif/CP210x/CH340 device in lsusb)"
echo "== serial ports =="
ls -l /dev/ttyACM* /dev/ttyUSB* 2>&1 || echo "(no /dev/ttyACM* or /dev/ttyUSB*)"
echo "== port =="
if [ -e "$PORT" ]; then echo "OK: $PORT exists"; else echo "MISSING: $PORT"; fi
echo "== chip_id (needs esptool; needs download mode if auto-reset fails) =="
if command -v esptool.py >/dev/null 2>&1; then
  esptool.py --chip esp32s3 --port "$PORT" chip_id || echo "(chip_id failed — try holding BOOT while connecting, see OPERATIONS.md)"
else
  echo "(esptool.py not on PATH — run extra-tools/install-esptool.sh or activate ESP-IDF)"
fi
echo "== groups (dialout needed for serial without sudo) =="
id -nG | tr ' ' '\n' | grep -qx dialout && echo "OK: in dialout" || echo "NOT in dialout: sudo usermod -a -G dialout \$USER, then re-login"

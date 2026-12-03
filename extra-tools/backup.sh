#!/bin/bash
# Back up the ENTIRE stock flash before the first flash over it.
# Usage: extra-tools/backup.sh [PORT] [OUTPUT]
# Output defaults to ./stock-backup-<date>.bin (16MB for this device).
# This backup is the only way back to stock firmware. Keep it off-device.
# If this fails, do NOT proceed to flash — fix the connection first.
set -euo pipefail
PORT="${1:-${PORT:-/dev/ttyACM0}}"
OUT="${2:-./stock-backup-$(date +%Y%m%d-%H%M%S).bin}"
if [ ! -e "$PORT" ]; then
  echo "ERROR: port $PORT not found. Run extra-tools/check-device.sh first." >&2
  exit 1
fi
echo "Reading 16MB flash from $PORT to $OUT (this takes a while)..."
esptool.py --chip esp32s3 --port "$PORT" --baud 460800 \
  read_flash 0x0 0x1000000 "$OUT"
sha256sum "$OUT"
echo "Backup saved: $OUT"

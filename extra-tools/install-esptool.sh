#!/bin/bash
# Install esptool.py standalone (no full ESP-IDF activation needed).
# ESP-IDF already bundles esptool; use this only if you want to flash
# from a plain shell. Creates ./extra-tools/.venv-esptool by default.
set -euo pipefail
VENV="${1:-./extra-tools/.venv-esptool}"
python3 -m venv "$VENV"
"$VENV/bin/pip" install --upgrade pip esptool
"$VENV/bin/esptool.py" --version
echo "Use it as: $VENV/bin/esptool.py --chip esp32s3 --port /dev/ttyACM0 ..."
echo "Or add it to PATH in this shell: export PATH=\"$PWD/$VENV/bin:\$PATH\""

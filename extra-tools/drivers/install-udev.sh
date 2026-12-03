#!/bin/bash
# Install the udev rules in this folder. Run once on the Ubuntu host.
set -euo pipefail
DIR="$(cd "$(dirname "$0")" && pwd)"
sudo cp "$DIR/99-espressif.rules" /etc/udev/rules.d/99-espressif.rules
sudo udevadm control --reload-rules
sudo udevadm trigger || true
echo "Installed. Now:"
echo "  1. sudo usermod -a -G dialout \$USER  (if not already in dialout)"
echo "  2. Re-login (dialout change needs a new login session)"
echo "  3. Unplug/replug the Metalio, then run ../check-device.sh"

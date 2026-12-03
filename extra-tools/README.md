# extra-tools — firmware download, host drivers, device checks

These tools are for the Ubuntu 26.04 host (native or dev container).
They do not build firmware; `idf.py build` does that. They move a
built firmware onto the Metalio E-Ink 4 over USB and check the device
is actually reachable first.

## Files

- `flash.sh` — firmware download tool (wrapper, not a flasher itself).
  Preferred path: `idf.py flash` (it reads the build's own
  `flasher_args.json`, so offsets are never hand-typed). Fallback:
  `esptool.py` with the offsets from that same file, or with a merged
  binary at `0x0`. See `OPERATIONS.md` before first use.
- `merge.sh` — make a single merged binary (`build/lalandeos-merged.bin`)
  from a build: bootloader + partition table + app, for one-shot
  flashing with `esptool.py write_flash 0x0`.
- `backup.sh` — read the whole 16MB flash back to a backup file
  BEFORE the first flash over stock firmware. Do not skip this.
- `install-esptool.sh` — `pip install esptool` in a venv, plus a
  `esptool.py --version` check. esptool also ships inside ESP-IDF;
  this is for flashing without activating the full IDF environment.
- `check-device.sh` — `lsusb` (Espressif `303a`), `/dev/ttyACM*`,
  `esptool.py chip_id`. Run this before every flash session.
- `drivers/` — host-side "drivers" for Ubuntu. There is no proprietary
  driver to install for the Metalio's native USB: ESP32-S3 USB-serial
  is the kernel's CDC-ACM driver. What Ubuntu actually needs is:
  udev rules + dialout membership. See `drivers/README.md`.

## Quick start (host)

```sh
extra-tools/drivers/install-udev.sh   # once, then replug + re-login if needed
extra-tools/check-device.sh           # must show the device before flashing
extra-tools/backup.sh                 # once, before first flash over stock
idf.py build
extra-tools/flash.sh                  # or: idf.py flash
idf.py monitor                        # Ctrl+] to exit
```

All scripts take `PORT` as first argument or env var, default
`/dev/ttyACM0` (Metalio native USB). If your device shows as
`/dev/ttyUSB0`, you are on an external UART adapter, not native USB —
that still works, but check the cable and the mux state first
(see `OPERATIONS.md` §3).

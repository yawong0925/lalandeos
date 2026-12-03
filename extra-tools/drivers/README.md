# Host drivers — Ubuntu 26.04

## There is no proprietary driver to install for this device

The Metalio E-Ink 4's native USB port is the ESP32-S3's own USB
peripheral. On Linux it appears as a CDC-ACM serial device
(`/dev/ttyACM0`) using the kernel's built-in `cdc_acm` driver, plus
USB JTAG for debugging. Nothing from Espressif, Silicon Labs, or
WCH needs to be downloaded for the native port.

What Ubuntu actually needs, and what is in this folder, is permission
to open that device:

1. `99-espressif.rules` — udev rules (Espressif `303a`, plus
   CP210x `10c4` and CH340 `1a86` for external UART adapters only).
2. Membership in the `dialout` group.

Install with `./install-udev.sh`, re-login, replug, then verify with
`../check-device.sh`.

## If the device does not appear

- Use a data-capable USB-C cable. Charge-only cables are the most
  common cause of "no port at all".
- Check `lsusb` for `303a`. If it is absent, the cable, port, or
  device power is the problem — no driver will fix that.
- If `lsusb` shows it but `/dev/ttyACM0` is missing, the udev rules
  or a stale `cdc_acm` bind is the problem: reload rules, replug,
  and check `dmesg | tail`.
- If the device appears as a USB disk instead of a serial port, the
  Metalio USB mux is in virtual-disk mode (see OPERATIONS.md §3).
  Switch it back to flash/debug mode before flashing — do not flash
  while it is a disk.
- If you are flashing via an external UART adapter
  (`/dev/ttyUSB0`), that adapter's driver IS needed, but on Ubuntu it
  is also in-kernel (CP210x, CH340). The udev rules cover those VIDs
  too. The native port is preferred: it also gives USB JTAG.

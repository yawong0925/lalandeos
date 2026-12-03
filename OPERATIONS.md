# Operations manual — firmware download / refresh for LalandeOS on Metalio E-Ink 4

Device: Metalio E-Ink 4, ESP32-S3, 800x480 SSD1677 e-ink, 16MB flash,
octal PSRAM. Host: Ubuntu 26.04, native or in the VS Code dev container
(`.devcontainer/`). Firmware source: this fork (CloudZao upstream,
LalandeOS test launcher). This manual covers USB download only — the
test build has no OTA update path.

Read §8 (watchouts) before the first flash. Most bricks in this
workflow are not bad firmware: they are a wrong offset, a wrong USB
mode, or a flash started while the device was a USB disk or a camera.

## 1. One-time host setup

```sh
# Native Ubuntu host (skip inside the dev container — it is already done):
sudo apt-get install git wget flex bison gperf python3 python3-pip \
  python3-venv cmake ninja-build ccache libffi-dev libssl-dev \
  dfu-util libusb-1.0-0
# ESP-IDF v5.5.6, esp32s3 only:
git clone --depth 1 --branch v5.5.6 --recursive https://github.com/espressif/esp-idf.git ~/esp/esp-idf
cd ~/esp/esp-idf && ./install.sh esp32s3
source ./export.sh   # every new shell; the dev container does this for you
# Device permission (once):
extra-tools/drivers/install-udev.sh
sudo usermod -a -G dialout $USER   # then re-login
extra-tools/check-device.sh         # must pass before any flash
```

## 2. Build

```sh
idf.py set-target esp32s3
idf.py build
```

Check the build output before flashing:

- `build/flasher_args.json` — this is the authority for offsets.
  Do not copy offsets from another project, another fork, or memory.
  In particular, do NOT use the WhiteAI strip's `0x80000` app offset
  for this fork: CloudZao uses the default IDF partition layout.
  Standard IDF layout (confirm in your own flasher_args.json):
  bootloader `0x0`, partition table `0x8000`, app `0x10000`,
  plus `boot_app0` at `0xe000` if present in your build.
- `build/*.bin` must exist for every file flasher_args.json lists.
  If a file is missing, the build did not finish — do not flash a
  partial build.

## 3. Put the device in the right USB mode — Metalio-specific

The Metalio's USB-C port is multiplexed by an FSUSB42UMX switch
(TCA9555 P0.0 `USB_MUX_SEL`):

| Mux state | Host sees | Flashing? |
|---|---|---|
| Flash / debug | Serial `/dev/ttyACM0` (+ JTAG) | YES — this is the flash mode |
| USB camera | UVC camera device | NO — this is the camera test path |
| Virtual disk (MSC) | USB storage disk | NO — do not flash while it is a disk |

Before flashing, confirm the host sees a serial port, not a disk or
a camera (`extra-tools/check-device.sh`, `lsusb` for Espressif `303a`).
If it shows as a disk, exit virtual-disk mode on the device first.
If it shows as a camera, switch the mux back to flash/debug first.
Flashing in either wrong mode will fail at best, and at worst writes
while another USB function owns the port.

Also: never start a UVC camera test and a flash in the same session
without stopping the camera session first (StopSession + mux back).
The camera test and the flasher both own USB, and they are mutually
exclusive by design upstream.

## 4. First flash (new device / stock firmware) — full download

Do this exactly once per device, in this order:

1. **Back up stock firmware first.** This is the only way back.
   ```sh
   extra-tools/backup.sh            # writes stock-backup-<date>.bin (16MB)
   sha256sum stock-backup-*.bin     # record the hash with the file
   ```
   Keep the backup off the device (host disk + a second copy).
   If backup fails, stop. Do not flash over stock without it.

2. **Full flash** (bootloader + partition table + app together):
   ```sh
   extra-tools/flash.sh             # preferred: idf.py flash, offsets from flasher_args.json
   ```
   Or, for a single merged binary (e.g. to flash from another machine):
   ```sh
   extra-tools/merge.sh             # -> build/lalandeos-merged.bin
   esptool.py --chip esp32s3 --port /dev/ttyACM0 write_flash 0x0 build/lalandeos-merged.bin
   ```

3. **First boot checks.** Watch `idf.py monitor`:
   - The e-ink screen does a full refresh on first boot. Wait for it
     to finish before pressing anything or powering off — interrupting
     a full refresh leaves a half-drawn frame, not a brick, but it
     looks like one until the next full refresh.
   - The test launcher should appear (Home: GUI, WiFi, Audio, Camera,
     Buttons, Volume, Microphone, 4G, BLE, BT Classic).
   - If it boot-loops, see §7 before reflashing.

## 5. Refresh (normal development loop) — app update

After the first full flash, the bootloader and partition table do not
need to be rewritten on every change, but `idf.py flash` is still the
safe default — it only rewrites what changed, using flasher_args.json:

```sh
idf.py build
extra-tools/flash.sh               # or: idf.py flash
idf.py monitor
```

App-only flashing by hand (only when you know the bootloader and
partition table are already correct for this build):

```sh
esptool.py --chip esp32s3 --port /dev/ttyACM0 write_flash 0x10000 build/lalandeos.bin
```

**Offset rules — getting these wrong is the classic brick:**

- Merged binary (bootloader + partitions + app in one file) -> `0x0` ONLY.
- App-only binary -> `0x10000` ONLY (confirm in flasher_args.json).
- Never flash an app-only binary at `0x0` (overwrites the bootloader).
- Never flash a merged binary at `0x10000` (the bootloader lands in
  the app slot and the device will not boot).
- Never change `--flash_size` away from `16MB` for this device, and
  never flash a binary built for a different partition layout without
  a full flash (bootloader + partition table + app together).

## 6. Verify after every flash

- `idf.py monitor`: boot log reaches the test launcher, no repeated
  reset loop, no "partition table invalid" / "bootloader checksum"
  errors.
- E-ink: one full refresh, then the launcher renders. Partial-refresh
  ghosting after many screen changes is normal on e-ink; a forced
  full refresh (every 15 partials in this fork's policy, or a reboot)
  clears it. Persistent ghosting after a full refresh is a panel
  problem, not a flash problem.
- Hardware tests: run GUI first (proves LVGL + panel + touch), then
  WiFi, then BT Classic (external module scan), then Camera (UVC
  detect, then still capture). Do not run Camera and BT audio tests
  concurrently with a flash or a USB-disk session.

## 7. Recovery

| Symptom | Do this |
|---|---|
| No serial port at all | Data cable? `lsusb` for `303a`? udev rules? dialout? Replug. See drivers/README.md. |
| Port exists, flash fails to connect | Hold BOOT while plugging in / starting the flash, release once the connection starts. This forces ROM download mode. |
| Boot loop after flash | Check monitor log first. If it says partition/bootloader mismatch, do a full flash (§4), not an app-only refresh. If it still loops, `esptool.py erase_flash` then full flash. |
| Half-drawn / ghosted e-ink | Reboot for a full refresh. Do not reflash for a display artifact alone. |
| Flashed the wrong binary / wrong offset | `erase_flash`, then full flash from a known-good build. If stock is needed, restore the §4 backup with `write_flash 0x0 stock-backup-*.bin` (merged whole-flash image). |
| Device shows as disk/camera, not serial | Switch the USB mux back to flash/debug (§3) before any further flash attempt. |

## 8. Watchouts — the list to check before every flash

1. **Backup before first flash.** No backup, no flash over stock.
2. **Offsets from flasher_args.json only.** Never from memory, never
   from another fork (WhiteAI's `0x80000` does not apply here).
3. **USB mode first.** Serial, not disk, not camera (§3).
4. **Cable matters.** Charge-only USB-C cables give no port at all.
5. **Power.** Do not flash on a nearly-dead battery, and do not
   unplug mid-flash. A power loss during a bootloader/partition write
   is the one case that needs ROM download mode + full reflash.
6. **One USB owner at a time.** No camera session, no virtual disk,
   no monitor session holding the port while flashing.
7. **Baud.** Default 460800 in the scripts. If a flash fails at high
   baud on a long/cheap cable, drop to 115200 before suspecting the
   firmware.
8. **Do not erase casually.** `erase_flash` wipes calibration/NVS
   data too. Use it for recovery (§7), not as a routine refresh step.
9. **E-ink is slow by design.** A full refresh takes seconds and the
   screen does not animate. Do not power-cycle because "nothing is
   happening" during a full refresh.
10. **Keep the build and the flash together.** Flash only binaries
    from the build you just ran. Mixing a new app with an old
    partition table (or vice versa) is a boot-loop recipe.
11. **Dev container vs host.** The container maps `/dev/ttyACM0` and
    `/dev/ttyUSB0`, but the host udev/dialout steps (§1) still apply.
    If the container cannot see the port, fix the host first.
12. **This test build has no OTA.** Every refresh is over USB.
    Do not look for an on-device update path that is not in this fork.

# LalandeOS — Metalio E-Ink 4 fork of CloudZao

Fork of [CloudZao/Metalio-E-INK4](https://github.com/CloudZao/Metalio-E-INK4)
for the OS, GUI, and all drivers of LalandeOS. Product apps (assistant,
reader, checklist, wallpaper, cloud, MCP) are removed. See `FORK.md` for
the full keep/remove list, the BT/camera corrections, and the untangling
still left before this builds cleanly.

## What is in here

- `main/lalande/` — LalandeOS test app: LVGL test launcher (GUI, WiFi,
  Audio, Camera, Buttons, Volume, Microphone, 4G, BLE, BT Classic),
  external-BT-module test, USB UVC camera test, e-ink flush policy.
- `main/boards/` — Metalio board + common drivers (SSD1677, CST816S,
  BT audio UART, UVC camera, battery, RTC, accel, SD, power).
- `main/display/` — Display base, orientation, gray AA, fontpack,
  plus the full upstream test suite:
  `screen/settings_screen/settings_test/` (aging, audio, battery,
  camera, cell, sensors, touch, WiFi, auto) and `screen/bluetooth_screen/`.
  The upstream suite is present for development, but it is NOT in
  `main/CMakeLists.txt` yet — it needs Lang/settings glue untangled
  first (see FORK.md). The LalandeOS launcher in `main/lalande/` is
  the built test app; the upstream suite is the reference/wiring source.
- `components/` — vendored esp-ml307 (4G), esp-wifi-connect, and
  esp_lvgl_port (with CloudZao's COLOR_DEPTH_1 patch).
- `.devcontainer/` — Ubuntu 26.04 + ESP-IDF v5.5.6 VS Code dev container.
  Open in VS Code, Reopen in Container, build/flash from inside.
- `extra-tools/` — firmware download tool (flash/merge/backup/check),
  host drivers (udev rules, dialout), device checks.
- `OPERATIONS.md` — firmware download / refresh manual: first flash,
  refresh, offsets, USB mux modes, recovery, and 12 watchouts.
  Read it before the first flash.
- `reference/` — the full CloudZao component manifest only.
  Reference only, not built.

## Build on a Linux box (not yet verified — see status below)

Prerequisites: ESP-IDF 5.5.x or 6.x, with `idf.py` on PATH and
`IDF_PATH` set. The component manager will fetch LVGL 9.5.0,
esp_lvgl_adapter 0.6.3, esp_lcd_touch_cst816s, and uart-uhci from
`main/idf_component.yml` on first build.

```sh
tar xzf lalandeos-*.tgz
cd lalandeos-lvgl
. $HOME/esp-idf/export.sh   # adjust to your ESP-IDF install
idf.py set-target esp32s3
idf.py build
```

Flash only after the build passes, and back up the stock firmware
first. Do not flash over the product firmware without a backup.

## Status — read before building

This tree has NOT been compiled in the workspace it was prepared in
(no ESP-IDF toolchain there). Known work left, documented in FORK.md:

- CloudZao's LVAdapterDisplay, product board glue, and product screens
  pull Lang / settings / power-policy / assistant glue. They are in
  `reference/` only; the LalandeOS test app replaces them, and the
  e-ink flush must be wired to esp_lvgl_adapter's draw_bitmap callback
  following `main/lalande/epd_flush.h`.
- Camera (UVC) and BT (external UART module) drivers are reused, but
  their upstream files also reference Lang error strings in one
  function each — stub or replace those before building.
- Test screens other than GUI / Camera / BT Classic are TODO stubs
  (they say TODO, never a fake PASS) until their drivers are wired.

## License / attribution

Upstream CloudZao files in this tree remain under their original
MIT license — see `LICENSE-CloudZao-MIT` (Copyright (c) 2026 CloudZao). New
LalandeOS files under `main/lalande/` are LalandeOS code; their
license is to be confirmed with the LalandeOS dual-license decision
(Core Apache 2.0 / Application Platform proprietary, as decided
2026-10-03 for LalandeOS generally).

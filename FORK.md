# LalandeOS fork of CloudZao Metalio-E-INK4 — OS, GUI, all drivers

## v2 additions (2026-11-04, on Eric's request)

- Full upstream test suite included:
  `main/display/screen/settings_screen/settings_test/` (30 files:
  aging, audio, battery, camera, cell, sensors, touch, WiFi, auto,
  plus settings_test_common) and `main/display/screen/bluetooth_screen/`
  (BT UI + UART protocol). Present in the tree, not yet in the build
  (needs Lang/settings glue — see "Untangling left").
- Vendored `components/esp_lvgl_port` (107 files, with CloudZao's
  COLOR_DEPTH_1 patch) alongside esp-ml307 and esp-wifi-connect.
- `.devcontainer/` — Ubuntu 26.04 + ESP-IDF v5.5.6, VS Code usable.
- `extra-tools/` — esptool-based firmware download tool, backup,
  merge, device check, and host drivers (udev rules).
- `OPERATIONS.md` — firmware download / refresh manual + watchouts.
  This is the document to read before flashing, not an appendix.

## Security patch (2026-12-02, before first compile)

- ESP-IDF v5.5.4 → **v5.5.6** (dev container + `OPERATIONS.md` §1).
  Carries the fixes for CVE-2026-113780 (ESP-TEE trap entry, Critical)
  and CVE-2026-113783 (lwIP DNS cache overflow, High).
- WAMR pinned to **WAMR-2.4.5** in `third-party-versions.md` (no WAMR
  code is vendored in this fork yet — the pin binds the future WASM
  runtime integration). Carries the fix for CVE-2026-54914
  (`wasi_poll_oneoff` heap overflow, High).
- Nothing else in the fork changed: same board, drivers, GUI, and
  hardware-test setup.

Upstream: https://github.com/CloudZao/Metalio-E-INK4
Fork scope (Eric, 2026-11-04): fork it for the OS, GUI, and all the
drivers for LalandeOS to start with. Product apps are NOT carried over:
no assistant/AI chat, no reader, no checklist, no wallpaper, no cloud
push, no MCP tools. What stays is the board, the LVGL GUI stack, and
every driver, plus a new LalandeOS hardware-test launcher.

## What is in this tree (170+ files, 1.5MB)

Kept, built (once the toolchain is present):
- `main/boards/common/` — board base, DualNetwork/WiFi/ML307/NT26 boards,
  BT audio codec + SimpleUart, UVC + ESP32 camera drivers, I2C bus +
  IOExpander, buttons, backlight, battery (BQ27220, CX25601N), RTC
  (PCF8563), accel (SC7A20H), SD + USB virtual disk, power policy.
  MCP tools (`boards/common/mcp/`) removed — product AI glue.
- `main/boards/metalio-e-ink-4/` — full Metalio board: config.h pins,
  SSD1677 driver, MetalioEpd_Init, CST816S touch, buttons, vibe, periph.
- `main/display/` — Display base, orientation, gray AA, fontpack.
- `main/lalande/` — NEW LalandeOS test app: app_main, test launcher,
  BT test, camera test, e-ink flush policy.
- `components/esp-ml307`, `components/esp-wifi-connect` — vendored
  upstream. `uart-uhci` is a managed component, not vendored.

Kept, reference only (NOT built — see "Untangling left"):
- `reference/bluetooth_screen/` — upstream BT UI + UART protocol.
- `reference/settings_screen/settings_test/` — upstream camera test row.
- `reference/cloudzao-idf_component.yml` — full upstream manifest.

## BT Classic — corrected finding (this is the key correction)

Earlier notes said "BT Classic NOT_SUPPORTED on ESP32-S3". That is true
for the ESP32-S3's own radio (BLE only, no BR/EDR), and it is now
superseded for this device: CloudZao's BT Classic is an EXTERNAL BT
audio module, not the S3 radio.
- UART2, TX GPIO48 / RX GPIO47, 115200 baud, SimpleUart.
- `MetalioPeriph_InitBtAudio()` begins that UART and applies mode 1.
- Protocol: `AT+MODE=1/2/3`, scan `AT+INQUIRING`, replies
  `AT+BT:<12 hex address><name>`, plus `SET MODE n`, `RECONNECT`,
  `INQUIRING START` lines.
- Audio path: BTAudioCodecDuplex over I2S (BCLK6 / WS43 / DOUT7 / DIN17).
- The LalandeOS BT Classic test (`main/lalande/bt_test.cc`) reuses
  exactly this protocol. It does not use Bluedroid/NimBLE Classic.

## Camera — corrected finding

Earlier notes said "camera NOT_PRESENT (no pins/driver)". Also
superseded for this device: CloudZao's camera is a USB UVC still camera.
- No board camera module; the camera is reached via the FSUSB42UMX USB
  mux (TCA9555 P0.0: camera vs flash/debug) + ESP-IDF USB host / UVC.
- `UsbUvcStill`: SelectUsbMux(camera) -> StartSession -> Detect
  (address + first resolution as ID) -> CaptureOne (JPEG) -> StopSession.
- Still photos only, no live preview. Must NOT run on the LVGL thread,
  must NOT run concurrently with the USB virtual disk.
- The LalandeOS camera test (`main/lalande/camera_test.cc`) follows
  exactly that lifecycle on a worker task with lv_async_call results.
- `Esp32Camera` also exists upstream but the Metalio board uses
  `UvcStillCamera`; the fork keeps both drivers, wires UVC.

## GUI — LVGL on the e-ink driver (confirmed path)

- LVGL 9.5.0 + esp_lvgl_adapter 0.6.3, I1 1-bit, HTILED, logical
  480x800, panel 800x480, CST816S touch (native portrait, no swap_xy).
- Partial refresh per frame, forced full refresh every 15 partials,
  boot/wake full refresh, BUSY coalescing (never block flush on BUSY).
- Page, don't scroll. No animations in test screens.
- `main/lalande/epd_flush.h` records that policy. It is NOT a copy of
  CloudZao's 2,319-line LVAdapterDisplay flush — that file is entangled
  with product screens and is reference-only until untangled.

## Untangling left (honest, not hidden)

A fork is not a clean drop-in. These upstream files pull product glue
and are therefore reference-only for now:
- `lv_adapter_display.cc` — application, assistant_screen, home_screen,
  book_screen, wallpaper, Lang, settings, power_policy, SD paths.
- `metalio_e_ink_4_board.cc` — PowerPolicy, BluetoothScreen, settings,
  SdCardManager, USB virtual disk, UVC camera Explain URL.
- `bluetooth_screen.cc` / `settings_test_camera.cc` — Lang strings,
  settings_common, haptic_feedback, reader types.
The fork work is to replace those with LalandeOS equivalents (test
launcher instead of home screen, plain status strings instead of Lang,
LalandeOS power policy instead of CloudZao's), or stub them minimally
for the test build. Until that is done, do NOT claim this tree builds.

## Build (not yet run)

No ESP-IDF toolchain is installed in this workspace (no idf.py).
On a machine with ESP-IDF 5.5.x/6.x:
  idf.py set-target esp32s3
  idf.py build
Then verify the app partition and font partition before any flash, and
back up the stock firmware first. The earlier screen contract is still
`../preview/index.html` (host preview, not an on-device result).

## Removed

- CloudZao product: application.cc, assistant, reader, checklist,
  wallpaper, cloud, MCP, protocols, locales, assets.
- WhiteAI raw-display path and the abandoned RawDisplay refactor
  (`../lalandeos-base/reference/raw-gui-abandoned/`) — superseded by
  this LVGL fork. The old `lalandeos-base/` WhiteAI strip is kept as
  reference only; do not build from it for LalandeOS.

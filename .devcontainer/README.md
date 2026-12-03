# VS Code dev container — Ubuntu 26.04 + ESP-IDF

Open this folder in VS Code, then **Dev Containers: Reopen in Container**.
VS Code builds the image from `.devcontainer/Dockerfile` (Ubuntu 26.04,
ESP-IDF v5.5.6, esp32s3 toolchain only) and attaches with the IDF
extension configured for `/opt/esp-idf` and port `/dev/ttyACM0`.

## Flashing from inside the container

The container maps `/dev/ttyACM0` and `/dev/ttyUSB0` through
(`runArgs` in `devcontainer.json`), but the device node must exist on
the host first. On the Ubuntu 26.04 host, before starting the container:

1. Install the udev rules: `extra-tools/drivers/install-udev.sh`
   (then unplug / replug the device, or `sudo udevadm trigger`).
2. Make sure your user is in `dialout`: `sudo usermod -a -G dialout $USER`
   and re-login.
3. Check the device appears: `extra-tools/check-device.sh`
   (look for Espressif VID `303a` in `lsusb`, and `/dev/ttyACM0`).

If VS Code cannot see the port, do not add `--privileged` blindly —
first check the host steps above; a missing udev rule or dialout
membership is the usual cause (see `OPERATIONS.md`).

## Build / flash / monitor inside the container

```sh
idf.py set-target esp32s3
idf.py build
idf.py flash monitor   # or: ../extra-tools/flash.sh
```

The container image is a build environment only. It does not contain
the Metalio firmware, and it does not flash anything on its own.

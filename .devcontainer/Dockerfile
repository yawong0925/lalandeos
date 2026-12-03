# LalandeOS dev container — Ubuntu 26.04 + ESP-IDF toolchain.
# Build with VS Code (Dev Containers) or: docker build -t lalandeos-dev .devcontainer
# ESP-IDF version: v5.5.6 (the version CloudZao's README points at for
# ESP32-S3 docs). Override at build time: --build-arg IDF_VERSION=v5.5.6
# If the ubuntu:26.04 tag is not yet published on your mirror, fall back
# to ubuntu:24.04 — the apt package list below is the same for both.
ARG UBUNTU_TAG=26.04
FROM ubuntu:${UBUNTU_TAG}

ARG IDF_VERSION=v5.5.6
ARG DEBIAN_FRONTEND=noninteractive
ENV IDF_PATH=/opt/esp-idf
ENV IDF_TOOLS_PATH=/opt/esp-idf-tools
ENV PATH="/opt/esp-idf-tools/tools:$PATH"

# ESP-IDF Linux prerequisites (Espressif docs, Ubuntu/Debian list),
# plus tools the LalandeOS workflow needs: USB/serial, git, jq, udev.
RUN apt-get update && apt-get install -y --no-install-recommends \
    git wget curl ca-certificates \
    flex bison gperf \
    python3 python3-pip python3-venv \
    cmake ninja-build ccache \
    libffi-dev libssl-dev \
    dfu-util libusb-1.0-0 libusb-1.0-0-dev \
    build-essential pkg-config \
    usbutils udev dialog \
    && rm -rf /var/lib/apt/lists/*

# A non-root dev user, in dialout so /dev/ttyACM* / /dev/ttyUSB* work
# without sudo inside the container (host still needs the udev rules in
# extra-tools/drivers/ for the device node to appear).
RUN useradd -m -s /bin/bash -G dialout,plugdev vscode \
    && mkdir -p /opt/esp-idf /opt/esp-idf-tools \
    && chown -R vscode:vscode /opt/esp-idf /opt/esp-idf-tools

USER vscode
WORKDIR /opt
RUN git clone --depth 1 --branch ${IDF_VERSION} --recursive \
        https://github.com/espressif/esp-idf.git /opt/esp-idf \
    && cd /opt/esp-idf \
    && ./install.sh esp32s3

# Pre-warm the IDF shell so `idf.py` works in every new terminal.
# VS Code's devcontainer.json also sources export.sh on attach.
RUN echo 'source /opt/esp-idf/export.sh > /dev/null 2>&1 || true' >> /home/vscode/.bashrc

USER vscode
WORKDIR /workspaces/lalandeos-lvgl
CMD ["/bin/bash"]

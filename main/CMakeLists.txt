# LalandeOS fork — main component (NOT yet compiled; see FORK.md).
# Built sources are ONLY the LalandeOS test app + the clean drivers.
# CloudZao's LVAdapterDisplay.cc, product board.cc, product screens,
# bluetooth_screen.cc and settings_test_camera.cc are in reference/ and
# are NOT listed here: they pull Lang, settings, power_policy, assistant
# and reader glue that the fork has not yet untangled.
idf_component_register(
    SRCS
        "lalande/app_main.cc"
        "lalande/test_screens.cc"
        "lalande/bt_test.cc"
        "lalande/camera_test.cc"
        "boards/metalio-e-ink-4/display/esp_lcd_panel_ssd1677.c"
        "boards/metalio-e-ink-4/display/metalio_epd.cc"
        "boards/metalio-e-ink-4/display/metalio_touch.c"
        "boards/metalio-e-ink-4/bus/metalio_i2c_bus.cc"
        "boards/metalio-e-ink-4/bus/metalio_io_expander.cc"
        "boards/common/camera/usb_uvc_still.cc"
        "boards/common/camera/uvc_still_camera.cc"
        "boards/common/power/bq27220_gauge.cc"
        "boards/common/power/cx25601n.cc"
        "boards/common/sensor/pcf8563.cc"
        "boards/common/sensor/sc7a20h.cc"
    INCLUDE_DIRS
        "lalande"
        "boards/metalio-e-ink-4"
        "boards/common"
        "boards/common/audio"
        "boards/common/board"
        "boards/common/bus"
        "boards/common/camera"
        "boards/common/power"
        "boards/common/sensor"
        "boards/common/storage"
        "boards/common/display"
        "boards/common/input"
        "boards/common/power_policy"
)

// LalandeOS fork entry point — replaces CloudZao's product Application.
// Order (mirrors CloudZao's board bring-up, minus the product screens):
//   1. MetalioEpd_Init(): SPI + SSD1677 panel (drivers in boards/.../display)
//   2. CST816S touch init (metalio_touch_init) — may be null; test app must
//      still work with physical buttons if touch is missing.
//   3. esp_lv_adapter_init() + register the SPI mono display
//      (ESP_LV_ADAPTER_DISPLAY_SPI_MONO_DEFAULT_CONFIG, ROTATE_0,
//      MONO_LAYOUT_HTILED) + register touch via esp_lv_adapter.
//   4. LalandeTestLauncher_Show(), then lv_timer_handler() loop.
// Steps 1-3 are written here as the intended wiring, with the exact
// adapter API names verified from CloudZao's lv_adapter_display.cc.
// This file has NOT been compiled: no ESP-IDF toolchain is installed in
// this workspace (checked: no idf.py, no ~/esp-idf, no /opt/esp-idf).
// Build it with ESP-IDF 5.5.x / 6.x on a machine with the toolchain, after
// the component manager resolves main/idf_component.yml.
#include "test_screens.h"
#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <lvgl.h>

static const char* TAG = "LalandeApp";

extern "C" void app_main(void) {
    ESP_LOGI(TAG, "LalandeOS fork: EPD + LVGL + hardware tests");
    // TODO (build wiring, not yet compiled):
    //   MetalioEpd_Init(&panel_io, &panel);
    //   metalio_touch_init(i2c_bus, &touch);  // may return not-found
    //   esp_lv_adapter_init(&adapter_cfg);     // 16KB task stack, core 1, PSRAM stack
    //   esp_lv_adapter_register_display(&mono_disp_cfg);
    //   esp_lv_adapter_register_touch(&touch_cfg);
    LalandeTestLauncher_Show();
    while (true) {
        lv_timer_handler();
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

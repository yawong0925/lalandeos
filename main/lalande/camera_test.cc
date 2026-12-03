// Camera test implementation — worker task + lv_async_call only.
// Upstream rules (usb_uvc_still.h): Start/Capture/Detect/Stop must NOT run
// on the LVGL thread; UVC must not run concurrently with USB virtual disk;
// after StopSession, do not touch MUX/power again (host stays installed).
#include "camera_test.h"
#include "boards/common/camera/usb_uvc_still.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <lvgl.h>
#include <cstring>

namespace {
LalandeCamResult s_result = {};
void PostResult(void*) {
    // Runs on the LVGL thread via lv_async_call.
    (void)0;
}
void DetectTask(void*) {
    UsbUvcStill::DetectInfo info{};
    esp_err_t err = UsbUvcStill::Detect(info, 8000);
    s_result.busy = false;
    s_result.ok = (err == ESP_OK && info.ok);
    if (s_result.ok) std::snprintf(s_result.id, sizeof(s_result.id), "%s", info.id_str);
    else std::snprintf(s_result.detail, sizeof(s_result.detail), "Detect failed: %s",
                       UsbUvcStill::ErrMessage(err));
    lv_async_call(PostResult, nullptr);
    vTaskDelete(nullptr);
}
void CaptureTask(void*) {
    UsbUvcStill::JpegBuffer jpeg{};
    esp_err_t err = UsbUvcStill::CaptureOne(jpeg, 20000);
    s_result.busy = false;
    s_result.ok = (err == ESP_OK);
    s_result.jpeg_len = s_result.ok ? jpeg.len : 0;
    if (!s_result.ok)
        std::snprintf(s_result.detail, sizeof(s_result.detail), "Capture failed: %s",
                      UsbUvcStill::ErrMessage(err));
    jpeg.Release();
    lv_async_call(PostResult, nullptr);
    vTaskDelete(nullptr);
}
}  // namespace

void LalandeCam_DetectAsync(void) {
    if (s_result.busy) return;
    s_result = {};
    s_result.busy = true;
    xTaskCreate(DetectTask, "lalande_cam_detect", 10 * 1024, nullptr, 5, nullptr);
}
void LalandeCam_CaptureAsync(void) {
    if (s_result.busy) return;
    s_result.busy = true;
    xTaskCreate(CaptureTask, "lalande_cam_capture", 10 * 1024, nullptr, 5, nullptr);
}
void LalandeCam_Stop(void) {
    if (UsbUvcStill::IsSessionActive()) UsbUvcStill::StopSession();
}
LalandeCamResult LalandeCam_LastResult(void) { return s_result; }

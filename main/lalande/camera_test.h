#pragma once
// Camera test — USB UVC still camera, not a board camera module.
// CloudZao board has NO camera pins/driver on the board config; its camera
// is UvcStillCamera: a USB camera reached through the FSUSB42UMX USB mux
// (TCA9555 P0.0 selects camera vs flash/debug) and ESP-IDF USB host / UVC.
// API reused from main/boards/common/camera/usb_uvc_still.h:
//   SelectUsbMux(camera) -> StartSession -> Detect / CaptureOne -> StopSession
// Rules from upstream, kept here: never call Start/Capture/Detect/Stop on
// the LVGL thread (run them on a worker task, post results with
// lv_async_call); never run UVC concurrently with the USB virtual disk;
// still photos only, no live preview.
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
// Start a worker-task UVC detect. Result is delivered via LalandeCam_Result.
void LalandeCam_DetectAsync(void);
// Start a worker-task still capture (JPEG, max ~5MB upstream). Call only
// after a successful detect, and never from the LVGL thread.
void LalandeCam_CaptureAsync(void);
void LalandeCam_Stop(void);  // StopSession + mux back to flash; safe to call on leave
// Last result, set by the worker via lv_async_call.
typedef struct {
    bool ok;
    bool busy;
    char id[40];       // DetectInfo.id_str: address + first resolution
    char detail[48];   // capture result / error string
    size_t jpeg_len;   // 0 unless a capture succeeded (JPEG stays in memory)
} LalandeCamResult;
LalandeCamResult LalandeCam_LastResult(void);
#ifdef __cplusplus
}
#endif

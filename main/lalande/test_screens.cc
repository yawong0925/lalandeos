// LalandeOS test launcher — LVGL 9, portrait 480x800 logical UI.
// E-ink rules: full-width buttons, no scroll containers, no animations.
// Each test screen: title, status label, [Run] button, [Back] button.
// Tests that have a real CloudZao driver call it; tests that do not yet
// have a wired driver say TODO, never a fake PASS.
#include "test_screens.h"
#include "bt_test.h"
#include "camera_test.h"
#include <cstdio>
#include <cstring>

static const char* kTests[] = {
    "GUI", "WiFi", "Audio", "Camera", "Buttons",
    "Volume", "Microphone", "4G", "BLE", "BT Classic",
};
static const char* kExpected[] = {
    "This screen renders = PASS",
    "Scan lists SSIDs; connect to saved AP = PASS",
    "Play tone + record loopback via I2S codec = PASS",
    "UVC Detect finds addr+resolution; Capture returns JPEG",
    "BOOT / POWER / VolUp / VolDown presses register",
    "TCA9555 P0.7 down / P1.0 up changes volume",
    "I2S mic (WS43/DIN17) records; level moves",
    "NT26 modem: AT + registration + CSQ, in 4G mode",
    "NimBLE scan lists BLE devices (S3 has BLE only)",
    "External BT module UART2 scan lists Classic devices",
};
static int s_current = -1;
static lv_obj_t* s_status = nullptr;

int LalandeTest_Count(void) { return (int)(sizeof(kTests) / sizeof(kTests[0])); }
const char* LalandeTest_Name(int i) {
    return (i >= 0 && i < LalandeTest_Count()) ? kTests[i] : "?";
}
static void SetStatus(const char* text) {
    if (s_status) lv_label_set_text(s_status, text);
}
static void BackCb(lv_event_t* e) {
    (void)e;
    s_current = -1;
    LalandeTestLauncher_Show();
}
static void RunCb(lv_event_t* e) {
    (void)e;
    if (s_current < 0) return;
    switch (s_current) {
        case 0: SetStatus("PASS: LVGL screen rendered"); break;
        case 3: { // Camera: worker-task detect, result via lv_async_call
            SetStatus("Detecting UVC... (worker task)");
            LalandeCam_DetectAsync();
            break;
        }
        case 9: { // BT Classic via external UART module
            if (!LalandeBt_Init()) { SetStatus("FAIL: BT UART2 not ready"); break; }
            if (!LalandeBt_Scan()) { SetStatus("FAIL: AT+INQUIRING not sent"); break; }
            SetStatus("Scanning external BT module... (AT+INQUIRING)");
            break;
        }
        default: {
            char buf[96];
            std::snprintf(buf, sizeof(buf), "TODO: wire driver for %s", kTests[s_current]);
            SetStatus(buf);
            break;
        }
    }
}
static lv_obj_t* MakeButton(lv_obj_t* parent, const char* text, lv_event_cb_t cb, int y) {
    lv_obj_t* btn = lv_btn_create(parent);
    lv_obj_set_size(btn, 440, 56);
    lv_obj_set_pos(btn, 20, y);
    lv_obj_t* label = lv_label_create(btn);
    lv_label_set_text(label, text);
    lv_obj_center(label);
    lv_obj_add_event_cb(btn, cb, LV_EVENT_CLICKED, nullptr);
    return btn;
}
static void OpenCb(lv_event_t* e) {
    int idx = (int)(intptr_t)lv_event_get_user_data(e);
    LalandeTest_Show(idx);
}
void LalandeTestLauncher_Show(void) {
    lv_obj_t* scr = lv_screen_active();
    lv_obj_clean(scr);
    s_status = nullptr;
    lv_obj_t* title = lv_label_create(scr);
    lv_label_set_text(title, "LalandeOS Hardware Test");
    lv_obj_set_pos(title, 20, 20);
    int y = 80;
    for (int i = 0; i < LalandeTest_Count(); i++) {
        char buf[64];
        std::snprintf(buf, sizeof(buf), "%s Test", kTests[i]);
        // lv_label_set_text copies the string, so the local buf is safe.
        lv_obj_t* btn = lv_btn_create(scr);
        lv_obj_set_size(btn, 440, 56);
        lv_obj_set_pos(btn, 20, y);
        lv_obj_t* label = lv_label_create(btn);
        lv_label_set_text(label, buf);
        lv_obj_center(label);
        lv_obj_add_event_cb(btn, OpenCb, LV_EVENT_CLICKED, (void*)(intptr_t)i);
        y += 64;
    }
    // 10 buttons x 64px from y=80 ends at 720, inside 800px portrait.
}
void LalandeTest_Show(int index) {
    if (index < 0 || index >= LalandeTest_Count()) return;
    s_current = index;
    lv_obj_t* scr = lv_screen_active();
    lv_obj_clean(scr);
    char title[64];
    std::snprintf(title, sizeof(title), "%s Test", kTests[index]);
    lv_obj_t* t = lv_label_create(scr);
    lv_label_set_text(t, title);
    lv_obj_set_pos(t, 20, 20);
    lv_obj_t* exp = lv_label_create(scr);
    lv_label_set_text(exp, kExpected[index]);
    lv_obj_set_pos(exp, 20, 60);
    lv_label_set_long_mode(exp, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(exp, 440);
    s_status = lv_label_create(scr);
    lv_label_set_text(s_status, "Not run");
    lv_obj_set_pos(s_status, 20, 180);
    lv_label_set_long_mode(s_status, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(s_status, 440);
    MakeButton(scr, "Run", RunCb, 280);
    MakeButton(scr, "Back", BackCb, 352);
}

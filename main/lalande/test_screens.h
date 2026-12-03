#pragma once
// LalandeOS hardware test launcher — LVGL 9 screens, e-ink rules:
// page, don't scroll; one screen at a time; text-first; no animations.
// This is the LalandeOS replacement for CloudZao's product screens.
// It is NOT yet an ESP-IDF build: see FORK.md for the untangling left
// (Lang/settings/power-policy glue in the reference drivers).
#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif
// Build the Home / test-launcher screen on the active LVGL screen.
void LalandeTestLauncher_Show(void);
// Show one test screen by index (0=GUI, 1=WiFi, 2=Audio, 3=Camera,
// 4=Buttons, 5=Volume, 6=Microphone, 7=4G, 8=BLE, 9=BT Classic).
void LalandeTest_Show(int index);
const char* LalandeTest_Name(int index);
int LalandeTest_Count(void);
#ifdef __cplusplus
}
#endif

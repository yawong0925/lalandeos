#pragma once
// BT Classic test — EXTERNAL module, not the ESP32-S3 radio.
// ESP32-S3 has BLE only and no BR/EDR Classic radio. CloudZao's BT is an
// external BT audio module on UART2: TX GPIO48 / RX GPIO47, 115200 baud,
// SimpleUart, AT commands. Verified in CloudZao:
//   MetalioPeriph_InitBtAudio(): uart.begin(BT_AUDIO_TX_PIN, BT_AUDIO_RX_PIN,
//   115200, UART_NUM_2); default mode 1 on boot.
//   Scan: send "AT+INQUIRYING\r\n" (upstream spelling), replies are lines
//   "AT+BT:<12 hex address><name>", mode switches "AT+MODE=1/2/3".
// This test reuses that protocol directly; it does NOT use ESP-IDF
// Bluedroid/NimBLE Classic APIs, which do not exist on S3.
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
bool LalandeBt_Init(void);                    // begin UART2, register RX callback
bool LalandeBt_Scan(void);                    // send AT+INQUIRING, returns false if UART not ready
// Latest scan result, updated from the UART RX callback (not LVGL thread).
// Returns number of devices found; names/addresses are copied out if given.
int LalandeBt_DeviceCount(void);
bool LalandeBt_Device(int idx, char* addr_out, size_t addr_sz, char* name_out, size_t name_sz);
#ifdef __cplusplus
}
#endif

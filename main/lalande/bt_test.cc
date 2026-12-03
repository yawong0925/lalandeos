// BT Classic test implementation — external module via SimpleUart.
// See bt_test.h for the verified upstream protocol. RX parsing mirrors
// CloudZao bluetooth_uart.cc: lines "AT+BT:<12 hex><name>".
#include "bt_test.h"
#include "boards/common/audio/SimpleUart.hpp"
#include "boards/metalio-e-ink-4/config.h"
#include <cstring>
#include <string>
#include <vector>

namespace {
constexpr int kMaxDevices = 32;
struct Dev { char addr[13]; char name[64]; };
Dev s_devs[kMaxDevices];
int s_count = 0;
bool s_init = false;
bool IsHex(char c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}
void OnRx(const std::vector<uint8_t>& data) {
    // SimpleUart delivers chunks; accumulate lines in a static buffer.
    static std::string buf;
    for (uint8_t b : data) {
        if (b == '\n') {
            std::string line = buf;
            buf.clear();
            while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
                line.pop_back();
            constexpr const char* kPrefix = "AT+BT:";
            if (line.rfind(kPrefix, 0) == 0 && line.size() >= strlen(kPrefix) + 12) {
                bool ok = true;
                for (int i = 0; i < 12; i++)
                    if (!IsHex(line[strlen(kPrefix) + i])) ok = false;
                if (ok && s_count < kMaxDevices) {
                    Dev& d = s_devs[s_count++];
                    std::snprintf(d.addr, sizeof(d.addr), "%.*s", 12,
                                  line.c_str() + strlen(kPrefix));
                    std::snprintf(d.name, sizeof(d.name), "%s",
                                  line.c_str() + strlen(kPrefix) + 12);
                }
            }
            if (line.find("INQUIRING START") != std::string::npos) s_count = 0;
        } else {
            buf.push_back((char)b);
        }
    }
}
}  // namespace

bool LalandeBt_Init(void) {
    if (s_init) return true;
    SimpleUart& uart = SimpleUart::getInstance();
    if (!uart.begin(BT_AUDIO_TX_PIN, BT_AUDIO_RX_PIN, 115200, UART_NUM_2)) return false;
    uart.registerCallback(OnRx);
    s_init = true;
    return true;
}
bool LalandeBt_Scan(void) {
    if (!s_init) return false;
    return SimpleUart::getInstance().sendString("AT+INQUIRING\r\n");
}
int LalandeBt_DeviceCount(void) { return s_count; }
bool LalandeBt_Device(int idx, char* addr_out, size_t addr_sz, char* name_out, size_t name_sz) {
    if (idx < 0 || idx >= s_count) return false;
    if (addr_out) std::snprintf(addr_out, addr_sz, "%s", s_devs[idx].addr);
    if (name_out) std::snprintf(name_out, name_sz, "%s", s_devs[idx].name);
    return true;
}

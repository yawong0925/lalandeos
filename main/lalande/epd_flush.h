#pragma once
// E-ink refresh policy for the LalandeOS LVGL fork — policy only, not a
// claimed drop-in replacement for CloudZao's LVAdapterDisplay flush.
// CloudZao's flush (reference/lv_adapter_display.cc in the old strip,
// and main/display/lv_adapter_display.cc upstream) is 2,319 lines and is
// entangled with product screens, Lang, settings, and power policy, so it
// is NOT copied into the build. This header records the policy the new
// flush must implement when it is wired to esp_lvgl_adapter's
// draw_bitmap callback:
//   - LVGL color format I1, layout HTILED, logical UI 480x800, panel 800x480.
//   - Partial refresh (SSD1677 0xCC) per frame; forced full refresh
//     (0xC7) every 15 partials, plus on boot, on wake from standby, and
//     on any screen that changes most of the frame (clears ghosting).
//   - Never block on panel BUSY inside the LVGL flush: if a refresh is
//     still in flight, coalesce the new frame and return flush_ready
//     immediately, then commit the coalesced frame when BUSY clears
//     (esp_timer, as upstream does). Touch must keep running during BUSY.
//   - Framebuffers in PSRAM: last / work / gray scratch, 48KB each
//     (800x480 / 8). Panel-side writes go through a DMA bounce buffer,
//     not PSRAM-direct DMA.
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
// Returns true if the next frame must be a full refresh.
bool LalandeEpd_NextIsFull(uint32_t partial_count);
// Call after a partial refresh completes; resets the counter on full.
uint32_t LalandeEpd_NoteRefresh(bool was_full, uint32_t partial_count);
#ifdef __cplusplus
}
#endif

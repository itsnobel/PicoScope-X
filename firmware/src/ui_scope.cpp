#include "ui_scope.h"
#include "tft_ili9341.h"

namespace {
constexpr uint16_t BG     = 0x0841;
constexpr uint16_t GRID   = 0x2104;
constexpr uint16_t CH0    = 0x07E0;
constexpr uint16_t CH1    = 0xFFE0;
constexpr uint16_t LOGIC  = 0x07FF;
constexpr uint16_t PANEL  = 0x0000;
} // namespace

void ui_draw_frame(const ScopeFrame& frame, size_t trig_idx, const PowerTelemetry& pwr) {
    (void)pwr;
    tft_fill_rect(0, 0, TFT_WIDTH, 180, BG);

    for (int x = 0; x < TFT_WIDTH; x += 32) tft_fill_rect(x, 0, 1, 180, GRID);
    for (int y = 0; y <= 180; y += 30) tft_fill_rect(0, y, TFT_WIDTH, 1, GRID);

    for (uint16_t x = 0; x < TFT_WIDTH; x++) {
        size_t s = (trig_idx + x) % SCOPE_SAMPLES;
        uint16_t y0 = 175 - (frame.ch0[s] * 165u) / 4095u;
        uint16_t y1 = 175 - (frame.ch1[s] * 165u) / 4095u;
        tft_pixel(x, y0, CH0);
        tft_pixel(x, y1, CH1);
    }

    tft_fill_rect(0, 182, TFT_WIDTH, 58, PANEL);
    for (uint8_t ch = 0; ch < 4; ch++) {
        uint16_t base_y = 192 + ch * 13;
        for (uint16_t x = 0; x < TFT_WIDTH; x++) {
            size_t s = (trig_idx + x) % SCOPE_SAMPLES;
            uint16_t y = (frame.logic[s] & (1u << ch)) ? (base_y - 6) : base_y;
            tft_pixel(x, y, LOGIC);
        }
    }
}

#include "ui_scope.h"

#include <algorithm>
#include "board_config.h"
#include "tft_ili9341.h"

namespace {

constexpr uint16_t COLOR_BG        = 0x0841u;
constexpr uint16_t COLOR_GRID      = 0x2104u;
constexpr uint16_t COLOR_AXIS      = 0x4208u;
constexpr uint16_t COLOR_CH0       = 0x07E0u; // Green
constexpr uint16_t COLOR_CH1       = 0xFFE0u; // Yellow
constexpr uint16_t COLOR_LOGIC     = 0x07FFu; // Cyan
constexpr uint16_t COLOR_PANEL_BG  = 0x0000u;
constexpr uint16_t COLOR_TRIG_OK   = 0x07E0u;
constexpr uint16_t COLOR_TRIG_AUTO = 0xF800u;
constexpr uint16_t COLOR_PWR_OK    = 0xFD20u;

constexpr uint16_t WAVE_TOP        = 16u;
constexpr uint16_t WAVE_HEIGHT     = 152u; // 16..167
constexpr uint16_t LOGIC_TOP       = 172u;
constexpr uint16_t LOGIC_HEIGHT    = 52u;  // 172..223
constexpr uint16_t STATUS_TOP      = 226u;
constexpr uint16_t STATUS_HEIGHT   = 14u;  // 226..239

inline uint16_t adc_to_wave_y(uint16_t sample) {
    const uint32_t clamped = std::min<uint32_t>(sample, picoscope_cfg::ADC_MAX_COUNTS);
    const uint32_t offset = (clamped * (WAVE_HEIGHT - 4u)) / picoscope_cfg::ADC_MAX_COUNTS;
    return static_cast<uint16_t>((WAVE_TOP + WAVE_HEIGHT - 2u) - offset);
}

void draw_grid() {
    for (uint16_t x = 0u; x < TFT_WIDTH; x += 32u) {
        tft::draw_vline(x, WAVE_TOP, WAVE_HEIGHT, COLOR_GRID);
    }
    for (uint16_t y = WAVE_TOP; y < WAVE_TOP + WAVE_HEIGHT; y += 30u) {
        tft::draw_hline(0u, y, TFT_WIDTH, COLOR_GRID);
    }
    tft::draw_hline(0u, WAVE_TOP + WAVE_HEIGHT / 2u, TFT_WIDTH, COLOR_AXIS);
}

void draw_trace(const uint16_t* samples, size_t trigger_offset, uint16_t color) {
    uint16_t prev_y = adc_to_wave_y(samples[trigger_offset % SCOPE_SAMPLES]);
    for (uint16_t x = 0u; x < TFT_WIDTH; x++) {
        const size_t idx = (trigger_offset + x) % SCOPE_SAMPLES;
        const uint16_t y = adc_to_wave_y(samples[idx]);

        const uint16_t y_start = std::min(prev_y, y);
        const uint16_t span = static_cast<uint16_t>(std::max(prev_y, y) - y_start + 1u);
        tft::draw_vline(x, y_start, span, color);
        prev_y = y;
    }
}

void draw_logic_channels(const ScopeFrame& frame, size_t trigger_offset) {
    tft::fill_rect(0u, LOGIC_TOP, TFT_WIDTH, LOGIC_HEIGHT, COLOR_PANEL_BG);

    for (uint8_t ch = 0u; ch < picoscope_cfg::LOGIC_CH_COUNT; ch++) {
        const uint16_t row_base = static_cast<uint16_t>(LOGIC_TOP + 9u + ch * 12u);
        const uint8_t bit_mask = static_cast<uint8_t>(1u << ch);

        uint8_t prev_high = (frame.logic[trigger_offset % SCOPE_SAMPLES] & bit_mask) ? 1u : 0u;
        for (uint16_t x = 0u; x < TFT_WIDTH; x++) {
            const size_t idx = (trigger_offset + x) % SCOPE_SAMPLES;
            const uint8_t high = (frame.logic[idx] & bit_mask) ? 1u : 0u;

            const uint16_t y_curr = high ? static_cast<uint16_t>(row_base - 6u) : row_base;
            const uint16_t y_prev = prev_high ? static_cast<uint16_t>(row_base - 6u) : row_base;
            const uint16_t y_top = std::min(y_prev, y_curr);
            const uint16_t h = static_cast<uint16_t>(std::max(y_prev, y_curr) - y_top + 1u);

            tft::draw_vline(x, y_top, h, COLOR_LOGIC);
            prev_high = high;
        }
    }
}

void draw_status_bars(const ScopeFrame& frame, const ScopeStats& stats, const PowerTelemetry& power) {
    // Top bar: trigger status indicator + sample-rate indicator block
    tft::fill_rect(0u, 0u, TFT_WIDTH, WAVE_TOP, COLOR_PANEL_BG);
    tft::fill_rect(4u, 3u, 10u, 10u, frame.triggered ? COLOR_TRIG_OK : COLOR_TRIG_AUTO);

    const uint16_t vpp0_bar = static_cast<uint16_t>(std::min(stats.vpp_ch0 * 24.0f, 90.0f));
    if (vpp0_bar > 0u) {
        tft::fill_rect(22u, 4u, vpp0_bar, 8u, COLOR_CH0);
    }

    const uint16_t vpp1_bar = static_cast<uint16_t>(std::min(stats.vpp_ch1 * 24.0f, 90.0f));
    if (vpp1_bar > 0u) {
        tft::fill_rect(120u, 4u, vpp1_bar, 8u, COLOR_CH1);
    }

    // Bottom bar: INA219 power rail indicator
    tft::fill_rect(0u, STATUS_TOP, TFT_WIDTH, STATUS_HEIGHT, COLOR_PANEL_BG);
    if (power.valid) {
        const uint16_t pwr_w = static_cast<uint16_t>(std::min(power.bus_volts * 18.0f, 220.0f));
        if (pwr_w > 0u) {
            tft::fill_rect(4u, STATUS_TOP + 3u, pwr_w, 8u, COLOR_PWR_OK);
        }
    }
}

} // namespace

namespace ui {

void draw_static_chrome() {
    tft::fill_screen(COLOR_BG);
    draw_grid();
}

void draw_frame(const ScopeFrame& frame, size_t trigger_offset,
                const ScopeStats& stats, const PowerTelemetry& power) {
    tft::fill_rect(0u, WAVE_TOP, TFT_WIDTH, WAVE_HEIGHT, COLOR_BG);
    draw_grid();

    const uint16_t trig_y = adc_to_wave_y(frame.trigger_level);
    tft::draw_hline(0u, trig_y, 8u, COLOR_TRIG_OK);

    draw_trace(frame.ch0, trigger_offset, COLOR_CH0);
    draw_trace(frame.ch1, trigger_offset, COLOR_CH1);

    draw_logic_channels(frame, trigger_offset);
    draw_status_bars(frame, stats, power);
}

} // namespace ui

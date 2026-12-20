#include "capture.h"

#include <algorithm>
#include <math.h>
#include "board_config.h"
#include "hardware/adc.h"
#include "hardware/gpio.h"
#include "hardware/timer.h"

namespace {

uint32_t g_sample_rate_hz = 500000u;
uint32_t g_frame_counter = 0u;

inline float counts_to_volts(uint16_t raw, const ChannelConfig& cfg) {
    const float adc_v = (static_cast<float>(raw) * picoscope_cfg::ADC_REF_VOLTS) /
                        static_cast<float>(picoscope_cfg::ADC_MAX_COUNTS);
    const float ratio = (cfg.attenuator_ratio > 0.0f) ? cfg.attenuator_ratio : 1.0f;
    return (adc_v / ratio) + cfg.offset_volts;
}

inline uint8_t read_logic_nibble() {
    const uint32_t all = gpio_get_all();
    return static_cast<uint8_t>((all >> picoscope_cfg::LOGIC_PIN_BASE) & 0x0Fu);
}

uint16_t sample_adc_channel(uint8_t input_idx, const ChannelConfig& cfg) {
    if (!cfg.enabled) {
        return 0u;
    }
    adc_select_input(input_idx);
    uint32_t sum = 0u;
    constexpr uint32_t oversample = 2u;
    for (uint32_t i = 0; i < oversample; i++) {
        sum += adc_read();
    }
    return static_cast<uint16_t>(sum / oversample);
}

} // namespace

namespace capture {

void init() {
    adc_init();
    adc_gpio_init(picoscope_cfg::PIN_ADC_CH0);
    adc_gpio_init(picoscope_cfg::PIN_ADC_CH1);
    adc_set_temp_sensor_enabled(false);

    for (uint8_t i = 0; i < picoscope_cfg::LOGIC_CH_COUNT; i++) {
        const uint8_t pin = static_cast<uint8_t>(picoscope_cfg::LOGIC_PIN_BASE + i);
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_IN);
        gpio_pull_down(pin);
    }
}

void set_sample_rate_hz(uint32_t sample_rate_hz) {
    if (sample_rate_hz < 1000u) {
        sample_rate_hz = 1000u;
    } else if (sample_rate_hz > 500000u) {
        sample_rate_hz = 500000u;
    }
    g_sample_rate_hz = sample_rate_hz;
}

uint32_t sample_rate_hz() {
    return g_sample_rate_hz;
}

void acquire_frame(ScopeFrame& frame, const ChannelConfig& ch0_cfg, const ChannelConfig& ch1_cfg) {
    frame.sample_rate_hz = g_sample_rate_hz;
    frame.triggered = false;

    const uint64_t period_us = (g_sample_rate_hz > 0u)
                                 ? std::max<uint64_t>(1ull, 1000000ull / g_sample_rate_hz)
                                 : 2ull;

    for (size_t i = 0; i < SCOPE_SAMPLES; i++) {
        const uint64_t t_start = time_us_64();

        frame.ch0[i] = sample_adc_channel(0u, ch0_cfg);
        frame.ch1[i] = sample_adc_channel(1u, ch1_cfg);
        frame.logic[i] = read_logic_nibble();

        if (period_us > 2ull) {
            while ((time_us_64() - t_start) < period_us) {
                tight_loop_contents();
            }
        }
    }

    if (ch0_cfg.coupling == CouplingMode::AC) {
        uint64_t acc = 0u;
        for (size_t i = 0; i < SCOPE_SAMPLES; i++) {
            acc += frame.ch0[i];
        }
        const int32_t mean = static_cast<int32_t>(acc / SCOPE_SAMPLES);
        for (size_t i = 0; i < SCOPE_SAMPLES; i++) {
            const int32_t centered = static_cast<int32_t>(frame.ch0[i]) - mean + 2048;
            frame.ch0[i] = static_cast<uint16_t>(std::clamp<int32_t>(centered, 0, 4095));
        }
    }

    if (ch1_cfg.coupling == CouplingMode::AC) {
        uint64_t acc = 0u;
        for (size_t i = 0; i < SCOPE_SAMPLES; i++) {
            acc += frame.ch1[i];
        }
        const int32_t mean = static_cast<int32_t>(acc / SCOPE_SAMPLES);
        for (size_t i = 0; i < SCOPE_SAMPLES; i++) {
            const int32_t centered = static_cast<int32_t>(frame.ch1[i]) - mean + 2048;
            frame.ch1[i] = static_cast<uint16_t>(std::clamp<int32_t>(centered, 0, 4095));
        }
    }
}

void compute_stats(const ScopeFrame& frame, const ChannelConfig& ch0_cfg,
                   const ChannelConfig& ch1_cfg, ScopeStats& stats) {
    uint16_t min0 = 4095u, max0 = 0u;
    uint16_t min1 = 4095u, max1 = 0u;

    for (size_t i = 0; i < SCOPE_SAMPLES; i++) {
        min0 = std::min(min0, frame.ch0[i]);
        max0 = std::max(max0, frame.ch0[i]);
        min1 = std::min(min1, frame.ch1[i]);
        max1 = std::max(max1, frame.ch1[i]);
    }

    stats.vpp_ch0 = counts_to_volts(max0, ch0_cfg) - counts_to_volts(min0, ch0_cfg);
    stats.vpp_ch1 = counts_to_volts(max1, ch1_cfg) - counts_to_volts(min1, ch1_cfg);

    const uint16_t mid = static_cast<uint16_t>((static_cast<uint32_t>(min0) + max0) / 2u);
    size_t crossings = 0u;
    size_t first_idx = SCOPE_SAMPLES;
    size_t last_idx = 0u;

    for (size_t i = 1; i < SCOPE_SAMPLES; i++) {
        if (frame.ch0[i - 1] < mid && frame.ch0[i] >= mid) {
            if (first_idx == SCOPE_SAMPLES) {
                first_idx = i;
            }
            last_idx = i;
            crossings++;
        }
    }

    if (crossings >= 2u && last_idx > first_idx && frame.sample_rate_hz > 0u) {
        const double cycles = static_cast<double>(crossings - 1u);
        const double span_sec = static_cast<double>(last_idx - first_idx) /
                                static_cast<double>(frame.sample_rate_hz);
        stats.freq_ch0_hz = static_cast<float>(cycles / span_sec);
    } else {
        stats.freq_ch0_hz = 0.0f;
    }

    stats.frame_counter = ++g_frame_counter;
}

} // namespace capture

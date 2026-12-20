#pragma once

#include <stddef.h>
#include <stdint.h>

inline constexpr size_t   SCOPE_SAMPLES = 320u;
inline constexpr uint16_t TFT_WIDTH     = 320u;
inline constexpr uint16_t TFT_HEIGHT    = 240u;

enum class TriggerEdge : uint8_t {
    Rising,
    Falling
};

enum class CouplingMode : uint8_t {
    DC,
    AC
};

struct ChannelConfig {
    CouplingMode coupling = CouplingMode::DC;
    float attenuator_ratio = 1.0f; // e.g., 1.0f or 0.1f for 10x divider
    float offset_volts = 0.0f;
    bool enabled = true;
};

struct ScopeFrame {
    uint16_t ch0[SCOPE_SAMPLES]{};
    uint16_t ch1[SCOPE_SAMPLES]{};
    uint8_t  logic[SCOPE_SAMPLES]{};
    uint32_t sample_rate_hz = 500000u;
    uint16_t trigger_level = 2048u;
    TriggerEdge trigger_edge = TriggerEdge::Rising;
    bool triggered = false;
};

struct PowerTelemetry {
    float bus_volts = 0.0f;
    float shunt_mv = 0.0f;
    float current_ma = 0.0f;
    float power_mw = 0.0f;
    bool valid = false;
};

struct ScopeStats {
    float vpp_ch0 = 0.0f;
    float vpp_ch1 = 0.0f;
    float freq_ch0_hz = 0.0f;
    uint32_t frame_counter = 0u;
};

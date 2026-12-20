#pragma once
#include <stddef.h>
#include <stdint.h>

inline constexpr size_t SCOPE_SAMPLES = 320;
inline constexpr uint16_t TFT_WIDTH   = 320;
inline constexpr uint16_t TFT_HEIGHT  = 240;

enum class TriggerEdge : uint8_t {
    Rising,
    Falling
};

struct ScopeFrame {
    uint16_t ch0[SCOPE_SAMPLES];
    uint16_t ch1[SCOPE_SAMPLES];
    uint8_t  logic[SCOPE_SAMPLES];
    uint16_t trigger_level = 2048;
    TriggerEdge edge = TriggerEdge::Rising;
};

struct PowerTelemetry {
    float bus_volts = 0.0f;
    float current_ma = 0.0f;
    float power_mw = 0.0f;
    bool valid = false;
};

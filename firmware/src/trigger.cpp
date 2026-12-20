#include "trigger.h"

namespace trigger {

size_t find_edge(ScopeFrame& frame, uint16_t hysteresis) {
    const uint16_t level = frame.trigger_level;
    const uint16_t lo = (level > hysteresis) ? static_cast<uint16_t>(level - hysteresis) : 0u;
    const uint16_t hi = (level + hysteresis < 4095u) ? static_cast<uint16_t>(level + hysteresis) : 4095u;

    const size_t max_search = (SCOPE_SAMPLES > TFT_WIDTH) ? (SCOPE_SAMPLES - TFT_WIDTH) : 1u;

    for (size_t i = 1; i < max_search; i++) {
        const uint16_t prev = frame.ch0[i - 1];
        const uint16_t curr = frame.ch0[i];

        if (frame.trigger_edge == TriggerEdge::Rising) {
            if (prev <= lo && curr >= hi) {
                frame.triggered = true;
                return i;
            }
        } else {
            if (prev >= hi && curr <= lo) {
                frame.triggered = true;
                return i;
            }
        }
    }

    frame.triggered = false;
    return 0u;
}

size_t find_logic_edge(const ScopeFrame& frame, uint8_t channel_mask, bool rising) {
    const uint8_t mask = static_cast<uint8_t>(channel_mask & 0x0Fu);
    if (mask == 0u) {
        return 0u;
    }

    const size_t max_search = (SCOPE_SAMPLES > TFT_WIDTH) ? (SCOPE_SAMPLES - TFT_WIDTH) : 1u;
    for (size_t i = 1; i < max_search; i++) {
        const uint8_t prev = static_cast<uint8_t>(frame.logic[i - 1] & mask);
        const uint8_t curr = static_cast<uint8_t>(frame.logic[i] & mask);

        if (rising && prev == 0u && curr != 0u) {
            return i;
        }
        if (!rising && prev != 0u && curr == 0u) {
            return i;
        }
    }
    return 0u;
}

} // namespace trigger

#include "trigger.h"

size_t find_trigger_index(const ScopeFrame& frame) {
    const uint16_t lvl = frame.trigger_level;
    const size_t limit = (SCOPE_SAMPLES > 2) ? (SCOPE_SAMPLES - 2) : 0;

    for (size_t i = 1; i < limit; i++) {
        uint16_t prev = frame.ch0[i - 1];
        uint16_t curr = frame.ch0[i];
        if (frame.edge == TriggerEdge::Rising && prev < lvl && curr >= lvl) {
            return i;
        }
        if (frame.edge == TriggerEdge::Falling && prev > lvl && curr <= lvl) {
            return i;
        }
    }
    return 0;
}

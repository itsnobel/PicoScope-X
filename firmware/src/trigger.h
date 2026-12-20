#pragma once

#include <stddef.h>
#include <stdint.h>
#include "scope_types.h"

namespace trigger {

size_t find_edge(ScopeFrame& frame, uint16_t hysteresis = 32u);
size_t find_logic_edge(const ScopeFrame& frame, uint8_t channel_mask, bool rising);

} // namespace trigger

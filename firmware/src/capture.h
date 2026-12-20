#pragma once

#include <stddef.h>
#include <stdint.h>
#include "scope_types.h"

namespace capture {

void init();
void set_sample_rate_hz(uint32_t sample_rate_hz);
uint32_t sample_rate_hz();
void acquire_frame(ScopeFrame& frame, const ChannelConfig& ch0_cfg, const ChannelConfig& ch1_cfg);
void compute_stats(const ScopeFrame& frame, const ChannelConfig& ch0_cfg,
                   const ChannelConfig& ch1_cfg, ScopeStats& stats);

} // namespace capture

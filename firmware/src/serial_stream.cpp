#pragma once

#include <stddef.h>
#include <stdint.h>
#include "scope_types.h"

namespace serial_stream {

void send_summary(const ScopeFrame& frame, size_t trigger_offset,
                  const ScopeStats& stats, const PowerTelemetry& power);
void send_csv_frame(const ScopeFrame& frame, size_t trigger_offset, size_t max_samples = 64u);

} // namespace serial_stream

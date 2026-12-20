#pragma once

#include <stddef.h>
#include <stdint.h>
#include "scope_types.h"

namespace ui {

void draw_static_chrome();
void draw_frame(const ScopeFrame& frame, size_t trigger_offset,
                const ScopeStats& stats, const PowerTelemetry& power);

} // namespace ui

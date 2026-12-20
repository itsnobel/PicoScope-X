#pragma once
#include "scope_types.h"

void serial_send_summary(const ScopeFrame& frame, size_t trig_idx, const PowerTelemetry& pwr);

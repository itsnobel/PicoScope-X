#pragma once

#include <stdint.h>
#include "scope_types.h"

namespace power {

void init();
bool is_present();
bool configure_calibration(uint16_t config_word = 0x399Fu, uint16_t cal_word = 4096u);
PowerTelemetry read_telemetry();

} // namespace power

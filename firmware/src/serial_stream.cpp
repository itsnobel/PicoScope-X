#include "serial_stream.h"
#include <stdio.h>

void serial_send_summary(const ScopeFrame& frame, size_t trig_idx, const PowerTelemetry& pwr) {
    printf("TRIG:%u,CH0:%u,CH1:%u,L0:%u,VBUS:%.3f\n",
           unsigned(trig_idx),
           unsigned(frame.ch0[trig_idx]),
           unsigned(frame.ch1[trig_idx]),
           unsigned(frame.logic[trig_idx] & 0x0F),
           pwr.valid ? pwr.bus_volts : -1.0f);
}

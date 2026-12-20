#include "serial_stream.h"

#include <algorithm>
#include <stdio.h>

namespace serial_stream {

void send_summary(const ScopeFrame& frame, size_t trigger_offset,
                  const ScopeStats& stats, const PowerTelemetry& power) {
    const size_t idx = trigger_offset % SCOPE_SAMPLES;
    const char edge_ch = (frame.trigger_edge == TriggerEdge::Rising) ? 'R' : 'F';

    printf("FRAME:%lu,TRIG:%u,EDGE:%c,LOCK:%d,SR:%lu,CH0:%u,CH1:%u,LOGIC:0x%X,"
           "VPP0:%.3f,VPP1:%.3f,FREQ0:%.1f,PWR_OK:%d,VBUS:%.3f,IMA:%.1f,MW:%.1f\n",
           static_cast<unsigned long>(stats.frame_counter),
           static_cast<unsigned>(idx),
           edge_ch,
           frame.triggered ? 1 : 0,
           static_cast<unsigned long>(frame.sample_rate_hz),
           static_cast<unsigned>(frame.ch0[idx]),
           static_cast<unsigned>(frame.ch1[idx]),
           static_cast<unsigned>(frame.logic[idx] & 0x0Fu),
           stats.vpp_ch0,
           stats.vpp_ch1,
           stats.freq_ch0_hz,
           power.valid ? 1 : 0,
           power.bus_volts,
           power.current_ma,
           power.power_mw);
}

void send_csv_frame(const ScopeFrame& frame, size_t trigger_offset, size_t max_samples) {
    const size_t count = std::min(max_samples, SCOPE_SAMPLES);
    printf("BEGIN_FRAME,%u\n", static_cast<unsigned>(count));
    for (size_t i = 0; i < count; i++) {
        const size_t s = (trigger_offset + i) % SCOPE_SAMPLES;
        printf("%u,%u,%u,%u\n",
               static_cast<unsigned>(i),
               static_cast<unsigned>(frame.ch0[s]),
               static_cast<unsigned>(frame.ch1[s]),
               static_cast<unsigned>(frame.logic[s] & 0x0Fu));
    }
    printf("END_FRAME\n");
}

} // namespace serial_stream

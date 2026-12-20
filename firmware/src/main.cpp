#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "board_config.h"
#include "scope_types.h"
#include "tft_ili9341.h"
#include "capture.h"
#include "trigger.h"
#include "power_ina219.h"
#include "ui_scope.h"
#include "serial_stream.h"

namespace {

void init_buttons() {
    const uint8_t btns[] = {
        picoscope_cfg::PIN_BTN_MODE,
        picoscope_cfg::PIN_BTN_TRIG,
    };
    for (uint8_t pin : btns) {
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_IN);
        gpio_pull_up(pin);
    }
}

void poll_buttons(ScopeFrame& frame, ChannelConfig& ch0_cfg, ChannelConfig& ch1_cfg,
                  bool& dump_csv_once) {
    static bool prev_mode = true;
    static bool prev_trig = true;

    const bool curr_mode = gpio_get(picoscope_cfg::PIN_BTN_MODE);
    const bool curr_trig = gpio_get(picoscope_cfg::PIN_BTN_TRIG);

    if (prev_mode && !curr_mode) {
        ch0_cfg.coupling = (ch0_cfg.coupling == CouplingMode::DC) ? CouplingMode::AC : CouplingMode::DC;
        ch1_cfg.coupling = ch0_cfg.coupling;
        dump_csv_once = true;
    }

    if (prev_trig && !curr_trig) {
        frame.trigger_edge = (frame.trigger_edge == TriggerEdge::Rising)
                                 ? TriggerEdge::Falling
                                 : TriggerEdge::Rising;
    }

    prev_mode = curr_mode;
    prev_trig = curr_trig;
}

} // namespace

int main() {
    stdio_init_all();
    sleep_ms(200);

    init_buttons();
    capture::init();
    capture::set_sample_rate_hz(500000u);
    power::init();
    tft::init();
    ui::draw_static_chrome();

    ChannelConfig ch0_cfg{};
    ChannelConfig ch1_cfg{};

    ScopeFrame frame{};
    frame.trigger_level = 2048u;
    frame.trigger_edge = TriggerEdge::Rising;

    ScopeStats stats{};
    PowerTelemetry power_data{};

    uint32_t loop_tick = 0u;
    bool dump_csv_once = false;

    while (true) {
        poll_buttons(frame, ch0_cfg, ch1_cfg, dump_csv_once);

        capture::acquire_frame(frame, ch0_cfg, ch1_cfg);
        const size_t trig_offset = trigger::find_edge(frame, 32u);
        capture::compute_stats(frame, ch0_cfg, ch1_cfg, stats);

        if ((loop_tick % 10u) == 0u) {
            power_data = power::read_telemetry();
        }

        ui::draw_frame(frame, trig_offset, stats, power_data);
        serial_stream::send_summary(frame, trig_offset, stats, power_data);

        if (dump_csv_once) {
            serial_stream::send_csv_frame(frame, trig_offset, 64u);
            dump_csv_once = false;
        }

        loop_tick++;
        sleep_ms(25);
    }
}

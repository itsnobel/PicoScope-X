#include "capture.h"
#include "board_config.h"
#include "hardware/adc.h"
#include "hardware/gpio.h"

void capture_init() {
    adc_init();
    adc_gpio_init(PIN_ADC_CH0);
    adc_gpio_init(PIN_ADC_CH1);

    for (uint8_t i = 0; i < LOGIC_CH_COUNT; i++) {
        uint8_t pin = LOGIC_PIN_BASE + i;
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_IN);
    }
}

void capture_frame(ScopeFrame& frame) {
    for (size_t i = 0; i < SCOPE_SAMPLES; i++) {
        adc_select_input(0);
        frame.ch0[i] = adc_read();
        adc_select_input(1);
        frame.ch1[i] = adc_read();
        frame.logic[i] = (gpio_get_all() >> LOGIC_PIN_BASE) & 0x0Fu;
    }
}

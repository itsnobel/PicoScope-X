#include "power_ina219.h"
#include "board_config.h"
#include "hardware/gpio.h"
#include "hardware/i2c.h"

void power_init() {
    i2c_init(i2c0, 400000);
    gpio_set_function(PIN_I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(PIN_I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(PIN_I2C_SDA);
    gpio_pull_up(PIN_I2C_SCL);
}

PowerTelemetry power_read() {
    PowerTelemetry out{};
    uint8_t reg = 0x02; // Bus Voltage register
    uint8_t raw[2] = {0};

    if (i2c_write_blocking(i2c0, INA219_ADDR, &reg, 1, true) != 1) return out;
    if (i2c_read_blocking(i2c0, INA219_ADDR, raw, 2, false) != 2) return out;

    uint16_t counts = (uint16_t(raw[0]) << 8) | raw[1];
    out.bus_volts = (counts >> 3) * 0.004f;
    out.valid = true;
    return out;
}

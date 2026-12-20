#include "power_ina219.h"

#include "board_config.h"
#include "hardware/gpio.h"
#include "hardware/i2c.h"

namespace {

constexpr uint8_t REG_CONFIG     = 0x00u;
constexpr uint8_t REG_SHUNT_V    = 0x01u;
constexpr uint8_t REG_BUS_V      = 0x02u;
constexpr uint8_t REG_POWER      = 0x03u;
constexpr uint8_t REG_CURRENT    = 0x04u;
constexpr uint8_t REG_CALIB      = 0x05u;

bool g_present = false;
uint16_t g_cal_word = 4096u;

bool write_reg16(uint8_t reg, uint16_t value) {
    uint8_t buf[3] = {
        reg,
        static_cast<uint8_t>(value >> 8),
        static_cast<uint8_t>(value & 0xFFu),
    };
    const int written = i2c_write_timeout_us(
        i2c0, picoscope_cfg::INA219_I2C_ADDR, buf, sizeof(buf), false, 5000u);
    return written == static_cast<int>(sizeof(buf));
}

bool read_reg16(uint8_t reg, uint16_t& out) {
    int w = i2c_write_timeout_us(
        i2c0, picoscope_cfg::INA219_I2C_ADDR, &reg, 1u, true, 5000u);
    if (w != 1) {
        return false;
    }
    uint8_t buf[2] = {0u, 0u};
    int r = i2c_read_timeout_us(
        i2c0, picoscope_cfg::INA219_I2C_ADDR, buf, sizeof(buf), false, 5000u);
    if (r != 2) {
        return false;
    }
    out = static_cast<uint16_t>((static_cast<uint16_t>(buf[0]) << 8) | buf[1]);
    return true;
}

} // namespace

namespace power {

void init() {
    i2c_init(i2c0, picoscope_cfg::I2C_BUS_HZ);
    gpio_set_function(picoscope_cfg::PIN_I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(picoscope_cfg::PIN_I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(picoscope_cfg::PIN_I2C_SDA);
    gpio_pull_up(picoscope_cfg::PIN_I2C_SCL);

    uint8_t probe = 0u;
    const int ret = i2c_read_timeout_us(
        i2c0, picoscope_cfg::INA219_I2C_ADDR, &probe, 1u, false, 5000u);
    g_present = (ret >= 0);

    if (g_present) {
        configure_calibration();
    }
}

bool is_present() {
    return g_present;
}

bool configure_calibration(uint16_t config_word, uint16_t cal_word) {
    g_cal_word = cal_word;
    if (!g_present) {
        return false;
    }
    if (!write_reg16(REG_CALIB, g_cal_word)) {
        return false;
    }
    return write_reg16(REG_CONFIG, config_word);
}

PowerTelemetry read_telemetry() {
    PowerTelemetry telemetry{};
    if (!g_present) {
        return telemetry;
    }

    uint16_t bus_raw = 0u;
    int16_t shunt_raw = 0;
    uint16_t curr_raw = 0u;
    uint16_t pwr_raw = 0u;

    if (!read_reg16(REG_BUS_V, bus_raw)) {
        return telemetry;
    }
    // Conversion ready flag (bit 1) check; skip invalid read if still converting
    if ((bus_raw & 0x0002u) == 0u && bus_raw == 0u) {
        return telemetry;
    }
    telemetry.bus_volts = static_cast<float>(bus_raw >> 3) * 0.004f;

    uint16_t tmp = 0u;
    if (read_reg16(REG_SHUNT_V, tmp)) {
        shunt_raw = static_cast<int16_t>(tmp);
        telemetry.shunt_mv = static_cast<float>(shunt_raw) * 0.01f;
    }
    if (read_reg16(REG_CURRENT, curr_raw)) {
        const int16_t curr_signed = static_cast<int16_t>(curr_raw);
        telemetry.current_ma = static_cast<float>(curr_signed) * 0.1f;
    }
    if (read_reg16(REG_POWER, pwr_raw)) {
        telemetry.power_mw = static_cast<float>(pwr_raw) * 2.0f;
    }

    telemetry.valid = true;
    return telemetry;
}

} // namespace power

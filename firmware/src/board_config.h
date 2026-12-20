#pragma once

#include <stdint.h>

namespace picoscope_cfg {

// SPI TFT (3.2-inch ILI9341-class display)
inline constexpr uint8_t  PIN_TFT_SCK       = 18;
inline constexpr uint8_t  PIN_TFT_MOSI      = 19;
inline constexpr uint8_t  PIN_TFT_CS        = 17;
inline constexpr uint8_t  PIN_TFT_DC        = 20;
inline constexpr uint8_t  PIN_TFT_RST       = 21;
inline constexpr uint8_t  PIN_TFT_BL        = 22;
inline constexpr uint32_t TFT_SPI_HZ        = 40000000u;

// Dual-channel analog front-end (RP2350 ADC0 / ADC1)
inline constexpr uint8_t  PIN_ADC_CH0       = 26;
inline constexpr uint8_t  PIN_ADC_CH1       = 27;
inline constexpr float    ADC_REF_VOLTS     = 3.3f;
inline constexpr uint16_t ADC_MAX_COUNTS    = 4095u;

// 4-channel logic analyzer inputs (GPIO 2..5)
inline constexpr uint8_t  LOGIC_PIN_BASE    = 2;
inline constexpr uint8_t  LOGIC_CH_COUNT    = 4;

// INA219 power monitor (I2C0)
inline constexpr uint8_t  PIN_I2C_SDA       = 4;
inline constexpr uint8_t  PIN_I2C_SCL       = 5;
inline constexpr uint32_t I2C_BUS_HZ        = 400000u;
inline constexpr uint8_t  INA219_I2C_ADDR   = 0x40u;

// Optional user buttons / rotary inputs (verify against final PCB netlist)
inline constexpr uint8_t  PIN_BTN_MODE      = 14;
inline constexpr uint8_t  PIN_BTN_TRIG      = 15;

} // namespace picoscope_cfg

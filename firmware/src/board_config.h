#pragma once
#include <stdint.h>

// SPI TFT (3.2-inch display)
inline constexpr uint8_t PIN_TFT_SCK  = 18;
inline constexpr uint8_t PIN_TFT_MOSI = 19;
inline constexpr uint8_t PIN_TFT_CS   = 17;
inline constexpr uint8_t PIN_TFT_DC   = 20;
inline constexpr uint8_t PIN_TFT_RST  = 21;
inline constexpr uint32_t TFT_SPI_HZ  = 40000000u;

// Dual-channel analog inputs
inline constexpr uint8_t PIN_ADC_CH0  = 26;
inline constexpr uint8_t PIN_ADC_CH1  = 27;

// 4-channel logic analyzer inputs (GPIO 2..5)
inline constexpr uint8_t LOGIC_PIN_BASE = 2;
inline constexpr uint8_t LOGIC_CH_COUNT = 4;

// INA219 I2C bus
inline constexpr uint8_t PIN_I2C_SDA    = 4;
inline constexpr uint8_t PIN_I2C_SCL    = 5;
inline constexpr uint8_t INA219_ADDR    = 0x40;

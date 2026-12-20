#include "tft_ili9341.h"
#include "board_config.h"
#include "scope_types.h"
#include "hardware/gpio.h"
#include "hardware/spi.h"
#include "pico/time.h"

namespace {
void cmd(uint8_t c) {
    gpio_put(PIN_TFT_DC, 0);
    gpio_put(PIN_TFT_CS, 0);
    spi_write_blocking(spi0, &c, 1);
    gpio_put(PIN_TFT_CS, 1);
}

void data(const uint8_t* buf, size_t len) {
    gpio_put(PIN_TFT_DC, 1);
    gpio_put(PIN_TFT_CS, 0);
    spi_write_blocking(spi0, buf, len);
    gpio_put(PIN_TFT_CS, 1);
}

void set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
    uint8_t col[4] = {uint8_t(x0 >> 8), uint8_t(x0), uint8_t(x1 >> 8), uint8_t(x1)};
    uint8_t row[4] = {uint8_t(y0 >> 8), uint8_t(y0), uint8_t(y1 >> 8), uint8_t(y1)};
    cmd(0x2A); data(col, 4);
    cmd(0x2B); data(row, 4);
    cmd(0x2C);
}
} // namespace

void tft_init() {
    spi_init(spi0, TFT_SPI_HZ);
    gpio_set_function(PIN_TFT_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_TFT_MOSI, GPIO_FUNC_SPI);

    for (uint8_t p : {PIN_TFT_CS, PIN_TFT_DC, PIN_TFT_RST}) {
        gpio_init(p);
        gpio_set_dir(p, GPIO_OUT);
    }
    gpio_put(PIN_TFT_CS, 1);
    gpio_put(PIN_TFT_RST, 0);
    sleep_ms(50);
    gpio_put(PIN_TFT_RST, 1);
    sleep_ms(120);

    cmd(0x01); sleep_ms(150);
    cmd(0x11); sleep_ms(120);
    uint8_t fmt = 0x55;
    cmd(0x3A); data(&fmt, 1);
    uint8_t mad = 0x28;
    cmd(0x36); data(&mad, 1);
    cmd(0x29); sleep_ms(50);
}

void tft_fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t rgb565) {
    if (x >= TFT_WIDTH || y >= TFT_HEIGHT) return;
    if (x + w > TFT_WIDTH) w = TFT_WIDTH - x;
    if (y + h > TFT_HEIGHT) h = TFT_HEIGHT - y;
    set_window(x, y, x + w - 1, y + h - 1);

    uint8_t line[TFT_WIDTH * 2];
    for (uint16_t i = 0; i < w; i++) {
        line[2 * i]     = rgb565 >> 8;
        line[2 * i + 1] = rgb565 & 0xFF;
    }
    gpio_put(PIN_TFT_DC, 1);
    gpio_put(PIN_TFT_CS, 0);
    for (uint16_t r = 0; r < h; r++) {
        spi_write_blocking(spi0, line, w * 2);
    }
    gpio_put(PIN_TFT_CS, 1);
}

void tft_pixel(uint16_t x, uint16_t y, uint16_t rgb565) {
    if (x >= TFT_WIDTH || y >= TFT_HEIGHT) return;
    set_window(x, y, x, y);
    uint8_t b[2] = {uint8_t(rgb565 >> 8), uint8_t(rgb565 & 0xFF)};
    data(b, 2);
}

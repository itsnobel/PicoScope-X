#include "tft_ili9341.h"

#include "board_config.h"
#include "scope_types.h"
#include "hardware/gpio.h"
#include "hardware/spi.h"
#include "pico/time.h"

namespace {

inline void cs_select() {
    gpio_put(picoscope_cfg::PIN_TFT_CS, 0);
}

inline void cs_deselect() {
    gpio_put(picoscope_cfg::PIN_TFT_CS, 1);
}

void write_cmd(uint8_t cmd) {
    gpio_put(picoscope_cfg::PIN_TFT_DC, 0);
    cs_select();
    spi_write_blocking(spi0, &cmd, 1);
    cs_deselect();
}

void write_data(const uint8_t* data, size_t len) {
    if (len == 0) {
        return;
    }
    gpio_put(picoscope_cfg::PIN_TFT_DC, 1);
    cs_select();
    spi_write_blocking(spi0, data, len);
    cs_deselect();
}

void write_cmd_data(uint8_t cmd, const uint8_t* data, size_t len) {
    write_cmd(cmd);
    write_data(data, len);
}

void set_addr_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
    const uint8_t col[4] = {
        static_cast<uint8_t>(x0 >> 8),
        static_cast<uint8_t>(x0 & 0xFFu),
        static_cast<uint8_t>(x1 >> 8),
        static_cast<uint8_t>(x1 & 0xFFu),
    };
    const uint8_t row[4] = {
        static_cast<uint8_t>(y0 >> 8),
        static_cast<uint8_t>(y0 & 0xFFu),
        static_cast<uint8_t>(y1 >> 8),
        static_cast<uint8_t>(y1 & 0xFFu),
    };
    write_cmd_data(0x2Au, col, sizeof(col));
    write_cmd_data(0x2Bu, row, sizeof(row));
    write_cmd(0x2Cu);
}

} // namespace

namespace tft {

void init() {
    spi_init(spi0, picoscope_cfg::TFT_SPI_HZ);
    spi_set_format(spi0, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);

    gpio_set_function(picoscope_cfg::PIN_TFT_SCK, GPIO_FUNC_SPI);
    gpio_set_function(picoscope_cfg::PIN_TFT_MOSI, GPIO_FUNC_SPI);

    const uint8_t out_pins[] = {
        picoscope_cfg::PIN_TFT_CS,
        picoscope_cfg::PIN_TFT_DC,
        picoscope_cfg::PIN_TFT_RST,
        picoscope_cfg::PIN_TFT_BL,
    };
    for (uint8_t pin : out_pins) {
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_OUT);
    }

    cs_deselect();
    gpio_put(picoscope_cfg::PIN_TFT_DC, 1);
    gpio_put(picoscope_cfg::PIN_TFT_BL, 1);

    // Hardware reset
    gpio_put(picoscope_cfg::PIN_TFT_RST, 0);
    sleep_ms(50);
    gpio_put(picoscope_cfg::PIN_TFT_RST, 1);
    sleep_ms(120);

    // Software reset & exit sleep
    write_cmd(0x01u);
    sleep_ms(150);
    write_cmd(0x11u);
    sleep_ms(120);

    // Power & frame control baseline for ILI9341
    const uint8_t pwctr_b[3] = {0x00u, 0xC1u, 0x30u};
    write_cmd_data(0xCFu, pwctr_b, sizeof(pwctr_b));

    const uint8_t pwr_seq[4] = {0x64u, 0x03u, 0x12u, 0x81u};
    write_cmd_data(0xEDu, pwr_seq, sizeof(pwr_seq));

    const uint8_t dtca[3] = {0x85u, 0x00u, 0x78u};
    write_cmd_data(0xE8u, dtca, sizeof(dtca));

    const uint8_t pwctr_a[5] = {0x39u, 0x2Cu, 0x00u, 0x34u, 0x02u};
    write_cmd_data(0xCBu, pwctr_a, sizeof(pwctr_a));

    const uint8_t prc[1] = {0x20u};
    write_cmd_data(0xF7u, prc, sizeof(prc));

    const uint8_t dtcb[2] = {0x00u, 0x00u};
    write_cmd_data(0xEAu, dtcb, sizeof(dtcb));

    const uint8_t pwctr1[1] = {0x23u};
    write_cmd_data(0xC0u, pwctr1, sizeof(pwctr1));

    const uint8_t pwctr2[1] = {0x10u};
    write_cmd_data(0xC1u, pwctr2, sizeof(pwctr2));

    const uint8_t vmctr1[2] = {0x3Eu, 0x28u};
    write_cmd_data(0xC5u, vmctr1, sizeof(vmctr1));

    const uint8_t vmctr2[1] = {0x86u};
    write_cmd_data(0xC7u, vmctr2, sizeof(vmctr2));

    // Landscape orientation + BGR order
    const uint8_t madctl[1] = {0x28u};
    write_cmd_data(0x36u, madctl, sizeof(madctl));

    // 16-bit RGB565 pixel interface
    const uint8_t pixfmt[1] = {0x55u};
    write_cmd_data(0x3Au, pixfmt, sizeof(pixfmt));

    // Frame rate 70 Hz
    const uint8_t frmctr1[2] = {0x00u, 0x1Bu};
    write_cmd_data(0xB1u, frmctr1, sizeof(frmctr1));

    // Disable 3Gamma
    const uint8_t gamma_en[1] = {0x00u};
    write_cmd_data(0xF2u, gamma_en, sizeof(gamma_en));

    // Display function control
    const uint8_t dfc[3] = {0x08u, 0x82u, 0x27u};
    write_cmd_data(0xB6u, dfc, sizeof(dfc));

    write_cmd(0x29u);
    sleep_ms(50);
}

void set_backlight(bool enabled) {
    gpio_put(picoscope_cfg::PIN_TFT_BL, enabled ? 1 : 0);
}

void fill_screen(uint16_t rgb565) {
    fill_rect(0, 0, TFT_WIDTH, TFT_HEIGHT, rgb565);
}

void fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t rgb565) {
    if (x >= TFT_WIDTH || y >= TFT_HEIGHT || w == 0 || h == 0) {
        return;
    }
    if (x + w > TFT_WIDTH) {
        w = static_cast<uint16_t>(TFT_WIDTH - x);
    }
    if (y + h > TFT_HEIGHT) {
        h = static_cast<uint16_t>(TFT_HEIGHT - y);
    }

    set_addr_window(x, y, static_cast<uint16_t>(x + w - 1), static_cast<uint16_t>(y + h - 1));

    uint8_t line_buf[TFT_WIDTH * 2u];
    const uint8_t hi = static_cast<uint8_t>(rgb565 >> 8);
    const uint8_t lo = static_cast<uint8_t>(rgb565 & 0xFFu);
    for (uint16_t i = 0; i < w; i++) {
        line_buf[2u * i] = hi;
        line_buf[2u * i + 1u] = lo;
    }

    gpio_put(picoscope_cfg::PIN_TFT_DC, 1);
    cs_select();
    for (uint16_t row = 0; row < h; row++) {
        spi_write_blocking(spi0, line_buf, static_cast<size_t>(w) * 2u);
    }
    cs_deselect();
}

void draw_pixel(uint16_t x, uint16_t y, uint16_t rgb565) {
    if (x >= TFT_WIDTH || y >= TFT_HEIGHT) {
        return;
    }
    set_addr_window(x, y, x, y);
    const uint8_t px[2] = {
        static_cast<uint8_t>(rgb565 >> 8),
        static_cast<uint8_t>(rgb565 & 0xFFu),
    };
    write_data(px, sizeof(px));
}

void draw_hline(uint16_t x, uint16_t y, uint16_t w, uint16_t rgb565) {
    fill_rect(x, y, w, 1u, rgb565);
}

void draw_vline(uint16_t x, uint16_t y, uint16_t h, uint16_t rgb565) {
    fill_rect(x, y, 1u, h, rgb565);
}

void write_rgb565_span(uint16_t x, uint16_t y, const uint16_t* pixels, size_t count) {
    if (pixels == nullptr || count == 0 || x >= TFT_WIDTH || y >= TFT_HEIGHT) {
        return;
    }
    const size_t max_len = static_cast<size_t>(TFT_WIDTH - x);
    const size_t draw_len = (count > max_len) ? max_len : count;

    set_addr_window(x, y, static_cast<uint16_t>(x + draw_len - 1u), y);

    uint8_t buf[TFT_WIDTH * 2u];
    for (size_t i = 0; i < draw_len; i++) {
        const uint16_t c = pixels[i];
        buf[2u * i] = static_cast<uint8_t>(c >> 8);
        buf[2u * i + 1u] = static_cast<uint8_t>(c & 0xFFu);
    }
    write_data(buf, draw_len * 2u);
}

} // namespace tft

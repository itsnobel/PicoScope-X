#include <stdio.h>
#include <math.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "hardware/dma.h"
#include "hardware/spi.h"
#include "hardware/pio.h"

// আপনার PCB অনুযায়ী পিনগুলো যাচাই করে নিন
constexpr uint PIN_TFT_SCK  = 18;
constexpr uint PIN_TFT_MOSI = 19;
constexpr uint PIN_TFT_CS   = 17;
constexpr uint PIN_TFT_DC   = 20;
constexpr uint PIN_TFT_RST  = 21;

constexpr uint PIN_ADC_CH0  = 26; // ADC0
constexpr uint PIN_ADC_CH1  = 27; // ADC1
constexpr uint LOGIC_BASE   = 2;  // GPIO 2..5 (4-ch logic)

constexpr uint16_t TFT_W = 320;
constexpr uint16_t TFT_H = 240;
constexpr size_t   SAMPLES = 320;

static uint16_t adc_buf_0[SAMPLES];
static uint16_t adc_buf_1[SAMPLES];
static uint8_t  logic_buf[SAMPLES];

// RGB565 কালার
constexpr uint16_t COL_BG     = 0x0841;
constexpr uint16_t COL_GRID   = 0x2104;
constexpr uint16_t COL_CH0    = 0x07E0; // সবুজ
constexpr uint16_t COL_CH1    = 0xFFE0; // হলুদ
constexpr uint16_t COL_LOGIC  = 0x07FF; // সায়ান
constexpr uint16_t COL_TEXT   = 0xFFFF;

static inline void tft_cmd(uint8_t c) {
    gpio_put(PIN_TFT_DC, 0);
    gpio_put(PIN_TFT_CS, 0);
    spi_write_blocking(spi0, &c, 1);
    gpio_put(PIN_TFT_CS, 1);
}

static inline void tft_data(const uint8_t* d, size_t len) {
    gpio_put(PIN_TFT_DC, 1);
    gpio_put(PIN_TFT_CS, 0);
    spi_write_blocking(spi0, d, len);
    gpio_put(PIN_TFT_CS, 1);
}

static void tft_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
    uint8_t col[4] = {uint8_t(x0 >> 8), uint8_t(x0 & 0xFF), uint8_t(x1 >> 8), uint8_t(x1 & 0xFF)};
    uint8_t row[4] = {uint8_t(y0 >> 8), uint8_t(y0 & 0xFF), uint8_t(y1 >> 8), uint8_t(y1 & 0xFF)};
    tft_cmd(0x2A); tft_data(col, 4);
    tft_cmd(0x2B); tft_data(row, 4);
    tft_cmd(0x2C);
}

static void tft_init() {
    spi_init(spi0, 40 * 1000 * 1000);
    gpio_set_function(PIN_TFT_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_TFT_MOSI, GPIO_FUNC_SPI);

    for (uint p : {PIN_TFT_CS, PIN_TFT_DC, PIN_TFT_RST}) {
        gpio_init(p);
        gpio_set_dir(p, GPIO_OUT);
    }
    gpio_put(PIN_TFT_CS, 1);
    gpio_put(PIN_TFT_RST, 0);
    sleep_ms(50);
    gpio_put(PIN_TFT_RST, 1);
    sleep_ms(120);

    tft_cmd(0x01); sleep_ms(150); // SWRESET
    tft_cmd(0x11); sleep_ms(120); // SLPOUT
    uint8_t pixfmt = 0x55;       // RGB565
    tft_cmd(0x3A); tft_data(&pixfmt, 1);
    uint8_t madctl = 0x28;       // ল্যান্ডস্কেপ + BGR
    tft_cmd(0x36); tft_data(&madctl, 1);
    tft_cmd(0x29); sleep_ms(50);  // DISPON
}

static void tft_fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
    if (x >= TFT_W || y >= TFT_H) return;
    if (x + w > TFT_W) w = TFT_W - x;
    if (y + h > TFT_H) h = TFT_H - y;
    tft_set_window(x, y, x + w - 1, y + h - 1);

    uint8_t line[TFT_W * 2];
    for (uint16_t i = 0; i < w; i++) {
        line[2 * i]     = color >> 8;
        line[2 * i + 1] = color & 0xFF;
    }
    gpio_put(PIN_TFT_DC, 1);
    gpio_put(PIN_TFT_CS, 0);
    for (uint16_t r = 0; r < h; r++) {
        spi_write_blocking(spi0, line, w * 2);
    }
    gpio_put(PIN_TFT_CS, 1);
}

static void tft_pixel(uint16_t x, uint16_t y, uint16_t color) {
    if (x >= TFT_W || y >= TFT_H) return;
    tft_set_window(x, y, x, y);
    uint8_t b[2] = {uint8_t(color >> 8), uint8_t(color & 0xFF)};
    tft_data(b, 2);
}

static void capture_signals() {
    for (size_t i = 0; i < SAMPLES; i++) {
        adc_select_input(0);
        adc_buf_0[i] = adc_read();
        adc_select_input(1);
        adc_buf_1[i] = adc_read();
        logic_buf[i] = (gpio_get_all() >> LOGIC_BASE) & 0x0F;
    }
}

static void draw_scope_ui() {
    tft_fill_rect(0, 0, TFT_W, 180, COL_BG);

    // গ্রিড
    for (int x = 0; x < TFT_W; x += 32) tft_fill_rect(x, 0, 1, 180, COL_GRID);
    for (int y = 0; y <= 180; y += 30) tft_fill_rect(0, y, TFT_W, 1, COL_GRID);

    // ডুয়াল চ্যানেল ওয়েভফর্ম
    for (size_t x = 0; x < SAMPLES; x++) {
        uint16_t y0 = 175 - (adc_buf_0[x] * 165) / 4095;
        uint16_t y1 = 175 - (adc_buf_1[x] * 165) / 4095;
        tft_pixel(x, y0, COL_CH0);
        tft_pixel(x, y1, COL_CH1);
    }

    // ৪-চ্যানেল লজিক অ্যানালাইজার বার
    tft_fill_rect(0, 182, TFT_W, 58, 0x0000);
    for (uint8_t ch = 0; ch < 4; ch++) {
        uint16_t base_y = 192 + ch * 13;
        for (size_t x = 0; x < SAMPLES; x++) {
            uint16_t y = (logic_buf[x] & (1u << ch)) ? (base_y - 6) : base_y;
            tft_pixel(x, y, COL_LOGIC);
        }
    }
}

int main() {
    stdio_init_all();
    adc_init();
    adc_gpio_init(PIN_ADC_CH0);
    adc_gpio_init(PIN_ADC_CH1);

    for (uint p = LOGIC_BASE; p < LOGIC_BASE + 4; p++) {
        gpio_init(p);
        gpio_set_dir(p, GPIO_IN);
    }

    tft_init();

    while (true) {
        capture_signals();
        draw_scope_ui();
        printf("CH0:%u,CH1:%u\n", adc_buf_0[0], adc_buf_1[0]);
        sleep_ms(30);
    }
}

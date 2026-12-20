#pragma once

#include <stddef.h>
#include <stdint.h>

namespace tft {

void init();
void set_backlight(bool enabled);
void fill_screen(uint16_t rgb565);
void fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t rgb565);
void draw_pixel(uint16_t x, uint16_t y, uint16_t rgb565);
void draw_hline(uint16_t x, uint16_t y, uint16_t w, uint16_t rgb565);
void draw_vline(uint16_t x, uint16_t y, uint16_t h, uint16_t rgb565);
void write_rgb565_span(uint16_t x, uint16_t y, const uint16_t* pixels, size_t count);

} // namespace tft

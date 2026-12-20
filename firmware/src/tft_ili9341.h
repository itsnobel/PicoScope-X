#pragma once
#include <stdint.h>

void tft_init();
void tft_fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t rgb565);
void tft_pixel(uint16_t x, uint16_t y, uint16_t rgb565);

#ifndef DISPLAY_H
#define DISPLAY_H

#include "main.h"
#include <stdint.h>

/* ===== CONFIG ===== */
#define DISPLAY_USE_SPI 0   // 0 = no SPI (build safe), 1 = enable later

/* Public functions */
void display_init(void);
void display_fill_color(uint16_t color);
void display_draw_pixel(uint16_t x, uint16_t y, uint16_t color);

#endif

#ifndef TINY_GFX_BITMAPS_H
#define TINY_GFX_BITMAPS_H

#include <stdint.h>

/*
 * Collection of 1-bit bitmap icons in COLUMN-MAJOR format (matching font format).
 * Each byte represents a vertical column of 8 pixels (LSB = top row / bit 0 = y0).
 * Array length = Width of the bitmap in bytes (for 8-pixel high icons).
 */

// 1. Lock Closed (8x8 pixels, 8 column bytes)
static const uint8_t tiny_gfx_icon_lock_closed[8] = {
    0x00, 0x78, 0x7E, 0x59, 0x59, 0x7E, 0x78, 0x00
};

// 2. Lock Open (8x8 pixels, 8 column bytes)
static const uint8_t tiny_gfx_icon_lock_open[8] = {
    0x00, 0x78, 0x7A, 0x59, 0x59, 0x7E, 0x78, 0x00
};

// 3. Smiley Face (8x8 pixels, 8 column bytes)
static const uint8_t tiny_gfx_icon_smiley[8] = {
    0x3C, 0x42, 0x95, 0xA1, 0xA1, 0x95, 0x42, 0x3C
};

// 4. Heart Icon (8x8 pixels, 8 column bytes)
static const uint8_t tiny_gfx_icon_heart[8] = {
    0x0C, 0x1E, 0x3E, 0x7C, 0x7C, 0x3E, 0x1E, 0x0C
};

// 5. Checkmark / Success (8x8 pixels, 8 column bytes)
static const uint8_t tiny_gfx_icon_check[8] = {
    0x30, 0x60, 0xC0, 0x60, 0x30, 0x18, 0x0C, 0x06
};

// 6. Warning Triangle (8x8 pixels, 8 column bytes)
static const uint8_t tiny_gfx_icon_warning[8] = {
    0x40, 0x70, 0x7C, 0x6F, 0x6F, 0x7C, 0x70, 0x40
};

// 7. USB Icon (8x8 pixels, 8 column bytes)
static const uint8_t tiny_gfx_icon_usb[8] = {
    0x00, 0x0C, 0x0A, 0x7F, 0x7F, 0x0A, 0x0C, 0x00
};

// 8. Battery Full (16x8 pixels, 16 column bytes)
static const uint8_t tiny_gfx_icon_battery_full[16] = {
    0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 
    0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x18, 0x18
};

#endif /* TINY_GFX_BITMAPS_H */

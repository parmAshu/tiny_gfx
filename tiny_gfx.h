#ifndef TINY_GFX_H
#define TINY_GFX_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef enum {
    TINY_GFX_COLOR_BLACK       = 0,
    TINY_GFX_COLOR_WHITE       = 1,
    TINY_GFX_COLOR_INVERT      = 2,
    TINY_GFX_COLOR_TRANSPARENT = 255
} tiny_gfx_color_t;

typedef enum {
    TINY_GFX_LINE_HORIZONTAL = 0,
    TINY_GFX_LINE_VERTICAL   = 1
} tiny_gfx_line_orient_t;

int32_t tiny_gfx_init(uint8_t *frame_buff_ptr, uint8_t width, uint8_t height);
int32_t tiny_gfx_draw_pixel(uint8_t *frame_buff_ptr, uint8_t x, uint8_t y, uint8_t pix);
int32_t tiny_gfx_draw_line(uint8_t *frame_buff_ptr, uint8_t orient, uint8_t x, uint8_t y, uint8_t len, uint8_t pix);
int32_t tiny_gfx_draw_char(uint8_t *frame_buff_ptr, uint8_t x, uint8_t y, char c, uint8_t size);
int32_t tiny_gfx_draw_string(uint8_t *frame_buff_ptr, uint8_t x, uint8_t y, const char *str, uint8_t size);
int32_t tiny_gfx_draw_string_no_null(uint8_t *frame_buff_ptr, uint8_t x, uint8_t y, const char *str, uint8_t str_len, uint8_t size);
int32_t tiny_gfx_draw_string_align_center(uint8_t *frame_buff_ptr, uint8_t y, char *str);
int32_t tiny_gfx_draw_bitmap(uint8_t *frame_buff_ptr, int16_t x, int16_t y, const uint8_t *bitmap, uint8_t w, uint8_t h);

#endif /* TINY_GFX_H */
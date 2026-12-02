#include <string.h>
#include "tiny_gfx.h"
#include "tiny_gfx_font.h"

static uint8_t *tiny_gfx_frame_buff = NULL;
static uint8_t tiny_gfx_disp_width = 128u;
static uint8_t tiny_gfx_disp_height = 64u;
static uint8_t tiny_gfx_disp_max_chars_in_width = 21u;
static uint8_t tiny_gfx_disp_max_chars_in_height = 8u;

// Calculate byte index in page-mapped SSD1306 buffer: (y / 8) * width + x
// Optimized with bitwise shift: (y >> 3) * width + x
static inline uint16_t get_pixel_byte_idx(uint8_t x, uint8_t y, uint8_t width) {
    return ((uint16_t)(y >> 3) * width) + x;
}

// Calculate bit index within the byte: y % 8
// Optimized with bitwise AND mask: y & 0x07
static inline uint8_t get_pixel_bit_idx(uint8_t y) {
    return y & 0x07U;
}

int32_t tiny_gfx_init(uint8_t *frame_buff_ptr, uint8_t width, uint8_t height) {
    if (frame_buff_ptr == NULL) {
        return -1;
    }
    tiny_gfx_frame_buff = frame_buff_ptr;
    tiny_gfx_disp_width = width;
    tiny_gfx_disp_height = height;
    tiny_gfx_disp_max_chars_in_height = (height / TINY_GFX_DISP_FONT_HEIGHT);
    tiny_gfx_disp_max_chars_in_width = (width / TINY_GFX_DISP_FONT_WIDTH);
    return 0;
}

int32_t tiny_gfx_draw_pixel(uint8_t *frame_buff_ptr, uint8_t x, uint8_t y, uint8_t pix) {
    // Fallback to initialized buffer if frame_buff_ptr is NULL
    if (frame_buff_ptr == NULL) {
        return -1;
    }

    // 1. Bounds check (clipping) to prevent buffer overflows
    if (x >= tiny_gfx_disp_width || y >= tiny_gfx_disp_height) {
        return -1;
    }

    // 2. Compute index (using uint16_t to avoid uint8_t overflow beyond index 255)
    uint16_t byte_idx = get_pixel_byte_idx(x, y, tiny_gfx_disp_width);
    uint8_t bit_mask = 1U << get_pixel_bit_idx(y);

    // 3. Direct in-place bitwise mutation
    if (pix == TINY_GFX_COLOR_WHITE) {
        frame_buff_ptr[byte_idx] |= bit_mask;
    } else if (pix == TINY_GFX_COLOR_BLACK) {
        frame_buff_ptr[byte_idx] &= ~bit_mask;
    } else if (pix == TINY_GFX_COLOR_INVERT) {
        frame_buff_ptr[byte_idx] ^= bit_mask;
    }

    return 0;
}

int32_t tiny_gfx_draw_line(uint8_t *frame_buff_ptr, uint8_t orient, uint8_t x, uint8_t y, uint8_t len, uint8_t pix) {
    if (frame_buff_ptr == NULL) {
        return -1;
    }

    // 1. Bounds check (clipping) to prevent buffer overflows
    if (orient == TINY_GFX_LINE_HORIZONTAL) {
        if ((x + len) > tiny_gfx_disp_width || y >= tiny_gfx_disp_height) {
            return -1;
        }
    } else if (orient == TINY_GFX_LINE_VERTICAL) {
        if (x >= tiny_gfx_disp_width || (y + len) > tiny_gfx_disp_height) {
            return -1;
        }
    }
    /* Unsupported line orientation */
    else {
        return -1;
    }

    int32_t ret = 0;
    for (uint8_t idx=0; ((idx<len) && (ret == 0)); idx++) {
        ret = tiny_gfx_draw_pixel(frame_buff_ptr, x, y, pix);

        if (orient == TINY_GFX_LINE_HORIZONTAL) {
            x++;
        } else if (orient == TINY_GFX_LINE_VERTICAL) {
            y++;
        } else {
            /* This will never be reached */
        }
    }

    return 0;
}

int32_t tiny_gfx_draw_char(uint8_t *frame_buff_ptr, uint8_t x, uint8_t y, char c, uint8_t size) {
    if (frame_buff_ptr == NULL) {
        return -1;
    }

    if (c < TINY_GFX_FONT_FIRST_CHAR || c > TINY_GFX_FONT_LAST_CHAR) {
        return -1;
    }

    uint8_t char_idx = (uint8_t)c - TINY_GFX_FONT_FIRST_CHAR;

    for (uint8_t col = 0; col < TINY_GFX_FONT_WIDTH; col++) {
        uint8_t line = tiny_gfx_font_5x7[char_idx][col];
        for (uint8_t row = 0; row < TINY_GFX_FONT_HEIGHT; row++) {
            uint8_t pixel = (line >> row) & 0x01;

            if (size <= 1) {
                tiny_gfx_draw_pixel(frame_buff_ptr, (uint8_t)(x + col), (uint8_t)(y + row), pixel);
            } else {
                for (uint8_t sx = 0; sx < size; sx++) {
                    for (uint8_t sy = 0; sy < size; sy++) {
                        tiny_gfx_draw_pixel(frame_buff_ptr, (uint8_t)(x + col * size + sx), (uint8_t)(y + row * size + sy), pixel);
                    }
                }
            }
        }
    }
    return 0;
}

int32_t tiny_gfx_draw_string(uint8_t *frame_buff_ptr, uint8_t x, uint8_t y, const char *str, uint8_t size) {
    
    if (str == NULL) {
        return -1;
    }
    
    if (frame_buff_ptr == NULL) {
        return -1;
    }

    uint8_t cur_x = x;
    uint8_t cur_y = y;

    int32_t ret = 0;
    while (((*str) && (ret == 0))) {
        if (*str == '\n') {
            cur_x = x;
            cur_y += (TINY_GFX_FONT_HEIGHT + 1) * size;
        } else {
            ret = tiny_gfx_draw_char(frame_buff_ptr, cur_x, cur_y, *str, size);
            cur_x += (TINY_GFX_FONT_WIDTH + 1) * size;
        }
        if (cur_x > (tiny_gfx_disp_width - ((TINY_GFX_DISP_FONT_WIDTH) * size))) {
            cur_x = 0u;
            cur_y += (TINY_GFX_DISP_FONT_HEIGHT) * size;
        }
        str++;
    }
    return 0;
}

int32_t tiny_gfx_draw_string_no_null(uint8_t *frame_buff_ptr, uint8_t x, uint8_t y, const char *str, uint8_t str_len, uint8_t size) {
    
    if (str == NULL) {
        return -1;
    }
    
    if (frame_buff_ptr == NULL) {
        return -1;
    }

    uint8_t cur_x = x;
    uint8_t cur_y = y;

    int32_t ret = 0;
    while ((str_len > 0u) && (ret == 0)) {
        if (*str == '\n') {
            cur_x = x;
            cur_y += (TINY_GFX_FONT_HEIGHT + 1) * size;
        } else {
            ret = tiny_gfx_draw_char(frame_buff_ptr, cur_x, cur_y, *str, size);
            cur_x += (TINY_GFX_FONT_WIDTH + 1) * size;
        }
        str++;
        str_len--;
    }
    return 0;
}

int32_t tiny_gfx_draw_string_align_center(uint8_t *frame_buff_ptr, uint8_t y, char *str) {
    int32_t ret = 0;
    uint8_t tmp_len, tmp_x;
    uint8_t str_len = strlen(str);

    while (str_len > 0u) {
        tmp_len = (str_len >= tiny_gfx_disp_max_chars_in_width)? tiny_gfx_disp_max_chars_in_width: str_len;
        tmp_x = ((tiny_gfx_disp_width >> 1u) - (((tmp_len >> 1U) * TINY_GFX_DISP_FONT_WIDTH) + (TINY_GFX_DISP_FONT_WIDTH_HALF * (tmp_len & 1u))));
        
        ret = tiny_gfx_draw_string_no_null(frame_buff_ptr, tmp_x, y, str, tmp_len, 1U);

        str_len -= tmp_len;
        str = str + tmp_len;
        y += TINY_GFX_DISP_FONT_HEIGHT;
    }

    return ret;
}

int32_t tiny_gfx_draw_bitmap(uint8_t *frame_buff_ptr, int16_t x, int16_t y, const uint8_t *bitmap, uint8_t w, uint8_t h) {
    if (frame_buff_ptr == NULL || bitmap == NULL) {
        return -1;
    }

    int32_t ret = 0;
    uint8_t pixel;
    for (uint8_t col = 0; ((col < w) && (ret == 0)); col++) {
        /* Always start with the first page of the segment/column */
        uint8_t line = bitmap[col];
        for (uint8_t i = 0; ((i < h) && (ret == 0)); i++) {
            pixel = (line >> (i & 7)) & 0x1;

            ret = tiny_gfx_draw_pixel(frame_buff_ptr, (x + col), (y + i), pixel);

            /* Last bit in the current page, advance to the next page byte for this column */
            if ((i & 7) == 7) {
                line = bitmap[(((i + 1) >> 3) * w) + col];
            }
        }
    }
    return ret;
}




#ifndef COLOR_H
#define COLOR_H

#include <stdint.h>
#include <stdio.h>

typedef struct _rgb {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} RGB;

RGB interpolate_colors(RGB color_1, RGB color_2, float percent);

#endif
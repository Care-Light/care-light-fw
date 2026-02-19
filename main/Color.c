#include "Color.h"

RGB interpolate_colors(RGB color_1, RGB color_2, float percent)
{
    float diff_r = (float) (color_2.r - color_1.r) * percent;
    float diff_g = (float) (color_2.g - color_1.g) * percent;
    float diff_b = (float) (color_2.b - color_1.b) * percent;

    uint8_t r = diff_r + color_1.r;
    uint8_t g = diff_g + color_1.g;
    uint8_t b = diff_b + color_1.b;
    RGB interpolated_color = { r, g, b };
    return interpolated_color;
}
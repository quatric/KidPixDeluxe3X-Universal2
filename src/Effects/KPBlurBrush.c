#include <stdlib.h>
#include <string.h>
#include "KPBlurBrush.h"

void KPBlurBrushStamp(uint8_t *pixels, int width, int height, size_t rowBytes, const uint8_t *pad, int padWidth,
                      int padHeight, int left, int top)
{
    // the part of the pad inside the picture, less its outermost pixels
    int x0 = left < 1 ? 1 : left, y0 = top < 1 ? 1 : top;
    int x1 = left + padWidth > width - 1 ? width - 1 : left + padWidth;
    int y1 = top + padHeight > height - 1 ? height - 1 : top + padHeight;
    if (x0 >= x1 || y0 >= y1) return;
    // the neighbourhood as it was: the rows from y0 - 1 to y1 and the columns from x0 - 1 to x1
    size_t span = (size_t)(x1 - x0 + 2) * 4;
    int rows = y1 - y0 + 2;
    uint8_t *copy = malloc(span * (size_t)rows);
    if (!copy) return;
    for (int r = 0; r < rows; r++)
        memcpy(copy + span * (size_t)r, pixels + (size_t)(y0 - 1 + r) * rowBytes + (size_t)(x0 - 1) * 4, span);
    for (int y = y0; y < y1; y++)
        for (int x = x0; x < x1; x++) {
            uint8_t m = pad[(size_t)(y - top) * (size_t)padWidth + (size_t)(x - left)];
            if (!m) continue;
            const uint8_t *c = copy + span * (size_t)(y - y0 + 1) + (size_t)(x - x0 + 1) * 4;
            uint8_t *out = pixels + (size_t)y * rowBytes + (size_t)x * 4;
            float w = (float)m / 255.0f, keep = 1.0f - w;
            w = w / 9.0f;
            for (int k = 0; k < 4; k++) {
                int sum = 0;
                for (int dy = -1; dy <= 1; dy++)
                    for (int dx = -1; dx <= 1; dx++)
                        sum += c[(ptrdiff_t)dy * (ptrdiff_t)span + dx * 4 + k];
                float v = (float)sum * w + (float)c[k] * keep + 0.5f;
                if (v <= 0.0f) v = 0.0f;
                unsigned u = (unsigned)v;
                out[k] = (uint8_t)(u > 255 ? 255 : u);
            }
        }
    free(copy);
}

#include <string.h>
#include "KPSmearBrush.h"

void KPSmearBrushReset(uint8_t *carry, int pen)
{
    memset(carry, 0xff, (size_t)pen * (size_t)pen * 4);
}

int KPSmearBrushStep(uint8_t *pixels, int width, int height, size_t rowBytes, uint8_t *carry, const uint8_t *pad,
                     int padWidth, int padHeight, int pen, int *left, int *top, int dx, int dy)
{
    // pick up: the square, slid inside the picture (left, top, then right, bottom, in the original's order)
    int pl = *left, pt = *top;
    if (pl < 0) pl = 0;
    if (pt < 0) pt = 0;
    if (pl + pen > width) pl = width - pen;
    if (pt + pen > height) pt = height - pen;
    if (pl < 0) pl = 0;
    if (pt < 0) pt = 0;
    for (int y = 0; y < pen; y++) {
        if (pt + y >= height) break;
        int n = pen;
        if (pl + n > width) n = width - pl;
        memcpy(carry + (size_t)y * (size_t)pen * 4, pixels + (size_t)(pt + y) * rowBytes + (size_t)pl * 4,
               (size_t)n * 4);
    }
    *left += dx;
    *top += dy;
    // the guard: the corner inside the picture shrunk by pen + 1 (a point test: the far edges are excluded)
    int inset = pen + 1;
    if (*left < inset || *left >= width - inset || *top < inset || *top >= height - inset) return 0;
    for (int y = 0; y < padHeight; y++) {
        int py = *top + y;
        if (py < 0 || py >= height) continue;
        for (int x = 0; x < padWidth; x++) {
            int px = *left + x;
            uint8_t m = pad[(size_t)y * (size_t)padWidth + (size_t)x];
            if (px < 0 || px >= width || !m) continue;
            const uint8_t *c = carry + ((size_t)y * (size_t)pen + (size_t)x) * 4;
            uint8_t *out = pixels + (size_t)py * rowBytes + (size_t)px * 4;
            float w = (float)m * 0.007874016f, keep = 1.0f - w;
            for (int k = 0; k < 4; k++) {
                float v = (float)c[k] * w + (float)out[k] * keep + 0.5f;
                if (v <= 0.0f) v = 0.0f;
                unsigned u = v >= 4294967296.0f ? 0xffffffffu : (unsigned)v;
                out[k] = (uint8_t)(u > 255 ? 255 : u);
            }
        }
    }
    return 1;
}

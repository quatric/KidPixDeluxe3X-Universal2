#include "RRamp.h"
#include <string.h>

void RColorTransform(uint8_t c[4], const int16_t xf[8])
{
    for (int i = 0; i < 4; i++) {
        int16_t v = (int16_t)(xf[4 + i] + (int16_t)(((uint32_t)c[i] * (int)xf[i]) >> 8));
        c[i] = v <= 0 ? 0 : (v < 0x100 ? (uint8_t)v : 0xff);
    }
}

static void takeColor(const uint8_t *p, const int16_t xf[8], uint8_t c[4])
{
    memcpy(c, p, 4);
    RColorTransform(c, xf);
}

void RBuildRamp(uint8_t out[768], const uint8_t *stops, const int16_t xf[8])
{
    uint16_t count = (uint16_t)(stops[0] | stops[1] << 8);
    uint8_t c[4];
    if (count < 2) {
        takeColor(stops + 3, xf, c);
        for (int i = 0; i < 256; i++)
            memcpy(out + i * 3, c, 3);
        return;
    }
    const uint8_t *p = stops;
    int index = 0;
    uint8_t next[4] = {0, 0, 0, 0};
    for (int seg = 1; seg < (int)count; seg++) {
        takeColor(p + 3, xf, c);
        unsigned r = c[0] * 0x100u, g = c[1] * 0x100u, b = c[2] * 0x100u;
        uint8_t cr = c[0], cg = c[1], cb = c[2];
        uint8_t steps = (uint8_t)(p[7] - p[2]);
        takeColor(p + 8, xf, next);
        uint8_t *dst = out + index * 3;
        for (int s = 0; s < steps; s++) {
            dst[0] = (uint8_t)(r >> 8);
            dst[1] = (uint8_t)(g >> 8);
            dst[2] = (uint8_t)(b >> 8);
            b = (uint16_t)((int)((next[2] * 0x100 - cb * 0x100) / (int)steps) + (int16_t)b);
            g = (uint16_t)((int)((next[1] * 0x100 - cg * 0x100) / (int)steps) + (int16_t)g);
            r = (uint16_t)((int)((next[0] * 0x100 - cr * 0x100) / (int)steps) + (int16_t)r);
            dst += 3;
        }
        index += steps;
        p += 5;
    }
    out[0x2fd] = next[0];
    out[0x2fe] = next[1];
    out[0x2ff] = next[2];
}

#include "RHsv.h"

int RHsvToRgb(int16_t hue, int16_t s, int16_t v, uint8_t *r, uint8_t *g, uint8_t *b)
{
    int sector = (int)hue / 60, rem = (int)hue % 60;
    int p = ((0xff - s) * (int)v + 0x7f) / 0xff;
    int d = (int16_t)(v - (int16_t)p);
    uint8_t up = (uint8_t)((d * rem + 0x1e) / 0x3c) + (uint8_t)p;
    uint8_t dn = (uint8_t)((d * (0x3c - rem) + 0x1e) / 0x3c) + (uint8_t)p;
    uint8_t V = (uint8_t)v, P = (uint8_t)p;
    switch (sector) {
    case 0:
        *r = V;
        *g = up;
        *b = P;
        break;
    case 1:
        *r = dn;
        *g = V;
        *b = P;
        break;
    case 2:
        *r = P;
        *g = V;
        *b = up;
        break;
    case 3:
        *r = P;
        *g = dn;
        *b = V;
        break;
    case 4:
        *r = up;
        *g = P;
        *b = V;
        break;
    case 5:
        *r = V;
        *g = P;
        *b = dn;
        break;
    default:
        return -1;
    }
    return 0;
}

void RRgbToHsv(uint8_t r, uint8_t g, uint8_t b, int16_t *h, int16_t *s, uint16_t *v)
{
    *h = 0;
    *s = 0;
    uint8_t gb = b <= g ? g : b;
    uint8_t mx = r < gb ? gb : r;
    uint8_t mn = g <= b ? g : b;
    if (r <= mn) mn = r;
    uint16_t V = mx;
    *v = V;
    int16_t delta = (int16_t)(V - mn);
    if (V != 0) *s = (int16_t)((delta * 0xff + (int)((int16_t)V >> 1)) / (int)(int16_t)V);
    if (*s < 1) return;
    int16_t half = (int16_t)(delta >> 1);
    int16_t hh;
    if (r == V) {
        hh = (int16_t)(((int)half + (int16_t)((uint16_t)g - (uint16_t)b) * 0x3c) / (int)delta);
    } else if (g == V) {
        hh = (int16_t)(((int)half + (int16_t)((uint16_t)b - (uint16_t)r) * 0x3c) / (int)delta + 0x78);
    } else if (b == V) {
        hh = (int16_t)(((int)half + (int16_t)((uint16_t)r - (uint16_t)g) * 0x3c) / (int)delta + 0xf0);
    } else {
        hh = *h;
    }
    *h = hh;
    if (hh < 0) {
        hh = (int16_t)(hh + 0x168);
        *h = hh;
    }
    if (0x167 < hh) *h = (int16_t)(hh - 0x168);
}

void RRainbowStep(RRainbowPen *pen, uint8_t *r, uint8_t *g, uint8_t *b)
{
    if (10 < pen->counter) {
        int16_t hue = 0, sat = 0;
        uint16_t val = 0;
        RRgbToHsv(pen->r, pen->g, pen->b, &hue, &sat, &val);
        hue = (int16_t)(hue + 2);
        RHsvToRgb((int16_t)(hue % 0x168), 0xff, 0xff, &pen->r, &pen->g, &pen->b);
        pen->counter = 0;
    }
    *r = pen->r;
    *g = pen->g;
    *b = pen->b;
}

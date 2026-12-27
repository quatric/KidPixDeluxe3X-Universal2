#include "KPColorEffects.h"
#include <stdlib.h>

static double (*kpRandom)(void) = drand48;

void KPSetRandom(double (*random01)(void))
{
    kpRandom = random01 ? random01 : drand48;
}

static uint8_t kpBrush[3] = {255, 0, 0};

void KPSetBrushColor(uint8_t r, uint8_t g, uint8_t b)
{
    kpBrush[0] = r;
    kpBrush[1] = g;
    kpBrush[2] = b;
}

// The engine's random number in lo...hi: round-half-up of lo + (hi - lo) * u.
static int randomRange(int lo, int hi)
{
    return (int)((float)(hi - lo) * (float)kpRandom() + 0.5f) + lo;
}

// Value is the largest channel, saturation the spread over the value in
// 0-255 (rounded), and hue the usual sextant angle with the engine's integer
// rounding. Hue stays 0 for greys.
void KPRGBToHSV(uint8_t r, uint8_t g, uint8_t b, int16_t *h, int16_t *s, int16_t *v)
{
    int max = r > g ? r : g;
    if (b > max) max = b;
    int min = r < g ? r : g;
    if (b < min) min = b;
    int delta = max - min;
    *h = 0;
    *s = 0;
    *v = (int16_t)max;
    if (max != 0) *s = (int16_t)((delta * 255 + (max >> 1)) / max);
    if (*s < 1) return;
    int half = delta >> 1;
    int hue;
    if (r == max)
        hue = (half + (g - b) * 60) / delta;
    else if (g == max)
        hue = (half + (b - r) * 60) / delta + 120;
    else
        hue = (half + (r - g) * 60) / delta + 240;
    if (hue < 0) hue += 360;
    if (hue > 359) hue -= 360;
    *h = (int16_t)hue;
}

void KPHSVToRGB(int16_t h, int16_t s, int16_t v, uint8_t *r, uint8_t *g, uint8_t *b)
{
    int sector = h / 60, rem = h % 60;
    int p = ((255 - s) * v + 127) / 255;
    int rising = (((v - p) * rem + 30) / 60 & 0xff) + p;
    int falling = (((v - p) * (60 - rem) + 30) / 60 & 0xff) + p;
    switch (sector) {
    case 0:
        *r = (uint8_t)v;
        *g = (uint8_t)rising;
        *b = (uint8_t)p;
        break;
    case 1:
        *r = (uint8_t)falling;
        *g = (uint8_t)v;
        *b = (uint8_t)p;
        break;
    case 2:
        *r = (uint8_t)p;
        *g = (uint8_t)v;
        *b = (uint8_t)rising;
        break;
    case 3:
        *r = (uint8_t)p;
        *g = (uint8_t)falling;
        *b = (uint8_t)v;
        break;
    case 4:
        *r = (uint8_t)rising;
        *g = (uint8_t)p;
        *b = (uint8_t)v;
        break;
    case 5:
        *r = (uint8_t)v;
        *g = (uint8_t)p;
        *b = (uint8_t)falling;
        break;
    default:
        break;
    }
}

static int16_t clampByte(int v)
{
    return (int16_t)(v < 0 ? 0 : v > 255 ? 255 : v);
}

void KPApplyEffect(KPEffect effect, int alternate, uint8_t *r, uint8_t *g, uint8_t *b)
{
    int16_t h, s, v;
    KPRGBToHSV(*r, *g, *b, &h, &s, &v);
    switch (effect) {
    case KPEffectGreyscale:
        s = 0;
        break;
    case KPEffectStripColor:
        // FUN_0001aaae: saturation to 0, or in the alternate mode one step down when it is not 0.
        if (!alternate)
            s = 0;
        else if (s != 0)
            s = (int16_t)(s - 1);
        break;
    case KPEffectSolarize:
        if (v > 127) v = (int16_t)(255 - v);
        v = clampByte(v * 2);
        break;
    case KPEffectPosterize:
        // Rounds the value to the nearest 64 (or 16) levels, capped at 255.
        v = clampByte(alternate ? (v + 16) & ~15 : (v + 64) & ~63);
        break;
    case KPEffectHueShift:
        h = (int16_t)(h + (alternate ? 330 : 30));
        break;
    case KPEffectXRay:
        // The X-ray brush (the base pixel effect) inverts each colour byte.
        *r = (uint8_t)~*r;
        *g = (uint8_t)~*g;
        *b = (uint8_t)~*b;
        return;
    case KPEffectSepia:
        // Hue 27, saturation 127, and the value lifted by 16 unless it is already 240 or more.
        h = 27;
        s = 127;
        if (v < 240) v = (int16_t)(v + 16);
        break;
    case KPEffectLighten:
        // Each channel moves 8 up (alternate: 8 down), stopping at 255 (0); no HSV step.
        if (alternate) {
            *r = *r < 8 ? 0 : (uint8_t)(*r - 8);
            *g = *g < 8 ? 0 : (uint8_t)(*g - 8);
            *b = *b < 8 ? 0 : (uint8_t)(*b - 8);
        } else {
            *r = *r >= 0xf8 ? 0xff : (uint8_t)(*r + 8);
            *g = *g >= 0xf8 ? 0xff : (uint8_t)(*g + 8);
            *b = *b >= 0xf8 ? 0xff : (uint8_t)(*b + 8);
        }
        return;
    case KPEffectPointilize:
        // Hue moves by -60..60 degrees (alternate -30..30) and wraps; value gains 0..127 (alternate 0..255).
        h = (int16_t)(h + randomRange(alternate ? -30 : -60, alternate ? 30 : 60));
        v = (int16_t)(v + randomRange(0, alternate ? 255 : 127));
        if (h >= 360)
            h = (int16_t)(h - 360);
        else if (h < 0)
            h = (int16_t)(h + 360);
        KPHSVToRGB(h, s, v, r, g, b);
        return;
    case KPEffectColorize: {
        // The colorize brush: hue and saturation of the brush colour, value of the pixel.
        int16_t bh, bs, bv;
        KPRGBToHSV(kpBrush[0], kpBrush[1], kpBrush[2], &bh, &bs, &bv);
        KPHSVToRGB(bh, bs, v, r, g, b);
        return;
    }
    case KPEffectNuclear:
        h = (int16_t)(h + 180);
        break;
    }
    KPHSVToRGB((int16_t)(h % 360), s, v, r, g, b);
}

void KPApplyNeighborEffect(KPNeighborEffect effect, uint8_t nr, uint8_t ng, uint8_t nb, uint8_t *r, uint8_t *g,
                           uint8_t *b)
{
    int16_t h, s, v, nh, ns, nv;
    KPRGBToHSV(*r, *g, *b, &h, &s, &v);
    KPRGBToHSV(nr, ng, nb, &nh, &ns, &nv);
    int d = v + 0x7f - nv;
    int out;
    if (effect == KPNeighborEmboss) {
        out = clampByte(d);
    } else if (d < 0) {
        out = 0;
    } else {
        if (d > 255) d = 255;
        if (d > 127) d = 255 - d;
        out = d * 2;
    }
    *r = *g = *b = (uint8_t)out;
}

float KPBrushFactor(uint8_t coverage, float denominator)
{
    if (coverage == 0 || denominator <= 0) return 0;
    if (coverage == 0xff) coverage = 0xfe;
    return (float)coverage / denominator;
}

uint8_t KPBlendBrushChannel(uint8_t brush, uint8_t dest, float factor)
{
    return (uint8_t)((int)((float)brush * factor + (float)dest * (1.0f - factor)) & 0xff);
}

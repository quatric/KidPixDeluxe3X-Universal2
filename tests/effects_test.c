#include <math.h>
#include "../src/Effects/KPColorEffects.h"
#include <stdio.h>
#include <stdlib.h>
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static double zero_random(void)
{
    return 0.0;
}
static double top_random(void)
{
    return 0.9999;
}

int main(void)
{
    int16_t h, s, v;
    KPRGBToHSV(255, 0, 0, &h, &s, &v);
    CHECK(h == 0 && s == 255 && v == 255);
    KPRGBToHSV(0, 255, 0, &h, &s, &v);
    CHECK(h == 120);
    KPRGBToHSV(0, 0, 255, &h, &s, &v);
    CHECK(h == 240);
    KPRGBToHSV(255, 255, 0, &h, &s, &v);
    CHECK(h == 60);
    KPRGBToHSV(90, 90, 90, &h, &s, &v);
    CHECK(h == 0 && s == 0 && v == 90);
    // The conversion round trips every colour to within a few levels.
    int worst = 0;
    for (int r = 0; r < 256; r += 5)
        for (int g = 0; g < 256; g += 5)
            for (int b = 0; b < 256; b += 5) {
                uint8_t R, G, B;
                KPRGBToHSV(r, g, b, &h, &s, &v);
                KPHSVToRGB(h, s, v, &R, &G, &B);
                int d = abs(R - r);
                if (abs(G - g) > d) d = abs(G - g);
                if (abs(B - b) > d) d = abs(B - b);
                if (d > worst) worst = d;
            }
    CHECK(worst <= 6);
    uint8_t r = 200, g = 50, b = 100;
    KPApplyEffect(KPEffectGreyscale, 0, &r, &g, &b);
    CHECK(r == 200 && g == 200 && b == 200);
    r = 10;
    g = 20;
    b = 30;
    KPApplyEffect(KPEffectSolarize, 0, &r, &g, &b);
    CHECK(b == 60); // value 30 doubles
    r = 10;
    g = 20;
    b = 250;
    KPApplyEffect(KPEffectSolarize, 0, &r, &g, &b);
    CHECK(b == 10); // 255-250, doubled
    r = 255;
    g = 0;
    b = 0;
    KPApplyEffect(KPEffectPosterize, 0, &r, &g, &b);
    CHECK(r == 255);
    r = 100;
    g = 100;
    b = 100;
    KPApplyEffect(KPEffectPosterize, 0, &r, &g, &b);
    CHECK(r == 128 && g == 128);
    r = 100;
    g = 100;
    b = 100;
    KPApplyEffect(KPEffectPosterize, 1, &r, &g, &b);
    CHECK(r == 112);
    // StripColor: saturation to 0 (grey), or in the alternate mode one step less saturated; grey stays grey.
    r = 200;
    g = 100;
    b = 50;
    KPApplyEffect(KPEffectStripColor, 0, &r, &g, &b);
    CHECK(r == g && g == b && r == 200);
    r = 200;
    g = 100;
    b = 50;
    KPApplyEffect(KPEffectStripColor, 1, &r, &g, &b);
    CHECK(r == 200 && b > 50 && b <= 52 && g > 100);
    r = 90;
    g = 90;
    b = 90;
    KPApplyEffect(KPEffectStripColor, 1, &r, &g, &b);
    CHECK(r == 90 && g == 90 && b == 90);
    r = 255;
    g = 0;
    b = 0;
    KPApplyEffect(KPEffectNuclear, 0, &r, &g, &b);
    CHECK(r == 0 && g == 255 && b == 255); // red to cyan
    r = 255;
    g = 0;
    b = 0;
    KPApplyEffect(KPEffectHueShift, 0, &r, &g, &b);
    CHECK(r == 255 && g == 128 && b == 0); // red +30 degrees
    r = 90;
    g = 90;
    b = 90;
    KPApplyNeighborEffect(KPNeighborEmboss, 90, 90, 90, &r, &g, &b);
    CHECK(r == 127 && g == 127 && b == 127);
    r = 200;
    g = 200;
    b = 200;
    KPApplyNeighborEffect(KPNeighborEmboss, 100, 100, 100, &r, &g, &b);
    CHECK(r == 227);
    r = 90;
    g = 90;
    b = 90;
    KPApplyNeighborEffect(KPNeighborEdge, 90, 90, 90, &r, &g, &b);
    CHECK(r == 254);
    r = 255;
    g = 255;
    b = 255;
    KPApplyNeighborEffect(KPNeighborEdge, 0, 0, 0, &r, &g, &b);
    CHECK(r == 0); // a sharp change goes dark
    r = 0;
    g = 0;
    b = 0;
    KPApplyNeighborEffect(KPNeighborEdge, 255, 255, 255, &r, &g, &b);
    CHECK(r == 0);
    r = 10;
    g = 200;
    b = 255;
    KPApplyEffect(KPEffectXRay, 0, &r, &g, &b);
    CHECK(r == 245 && g == 55 && b == 0);
    // Sepia: hue 27, saturation 127, value + 16 (not past 240).
    r = 200;
    g = 50;
    b = 50;
    {
        int16_t h, sat, v;
        KPRGBToHSV(200, 50, 50, &h, &sat, &v);
        KPApplyEffect(KPEffectSepia, 0, &r, &g, &b);
        KPRGBToHSV(r, g, b, &h, &sat, &v);
        CHECK(h >= 26 && h <= 28 && sat >= 125 && sat <= 128 && v == 216);
    }
    r = 10;
    g = 10;
    b = 245;
    KPApplyEffect(KPEffectSepia, 0, &r, &g, &b);
    CHECK(b == 245 || r == 245 || g == 245); // value 245 is left alone
    r = 100;
    g = 250;
    b = 255;
    KPApplyEffect(KPEffectLighten, 0, &r, &g, &b);
    CHECK(r == 108 && g == 255 && b == 255);
    r = 100;
    g = 5;
    b = 255;
    KPApplyEffect(KPEffectLighten, 1, &r, &g, &b);
    CHECK(r == 92 && g == 0 && b == 247);
    // Pointilize: hue -60..60 (alternate -30..30) and value 0..127 (alternate 0..255), wrapping the hue.
    KPSetRandom(zero_random);
    r = 255;
    g = 0;
    b = 0;
    KPApplyEffect(KPEffectPointilize, 0, &r, &g, &b);
    {
        int16_t h, sat, v;
        KPRGBToHSV(r, g, b, &h, &sat, &v);
        CHECK(h >= 299 && h <= 301 && sat == 255 && v == 255);
    } // 0 - 60 wraps to 300 (the engine's hue rounding makes magenta 301)
    KPSetRandom(top_random);
    // Value 255 + 127 does not fit a byte and wraps, as in the engine (382 - 256 = 126); hue 0 + 60 = 60.
    r = 255;
    g = 0;
    b = 0;
    KPApplyEffect(KPEffectPointilize, 0, &r, &g, &b);
    {
        int16_t h, sat, v;
        KPRGBToHSV(r, g, b, &h, &sat, &v);
        CHECK(h >= 59 && h <= 61 && v == 126);
    }
    KPSetRandom(0);
    // Colorize: brush hue and saturation with the pixel's value.
    KPSetBrushColor(0, 0, 255); // pure blue: hue 240, saturation 255
    r = 100;
    g = 100;
    b = 100;
    KPApplyEffect(KPEffectColorize, 0, &r, &g, &b);
    CHECK(b == 100 && r == 0 && g == 0);
    r = 200;
    g = 50;
    b = 20;
    {
        int16_t h, sat, v;
        KPRGBToHSV(r, g, b, &h, &sat, &v);
        KPApplyEffect(KPEffectColorize, 0, &r, &g, &b);
        CHECK(b == v && r == 0 && g == 0);
    }
    KPSetBrushColor(128, 128, 128); // grey brush: saturation 0 turns the pixel grey
    r = 200;
    g = 50;
    b = 20;
    KPApplyEffect(KPEffectColorize, 0, &r, &g, &b);
    CHECK(r == 200 && g == 200 && b == 200);
    // Real brush blend: factor = coverage / denominator (255 counts as 254); out = brush * f + dest * (1 - f).
    CHECK(KPBrushFactor(0, 100) == 0 && KPBrushFactor(100, 0) == 0 && KPBrushFactor(100, -5) == 0);
    CHECK(KPBrushFactor(254, 254) == 1.0f && KPBrushFactor(255, 254) == 1.0f);
    CHECK(fabsf(KPBrushFactor(127, 254) - 0.5f) < 1e-6);
    CHECK(KPBlendBrushChannel(200, 100, 0.5f) == 150 && KPBlendBrushChannel(200, 100, 0) == 100 &&
          KPBlendBrushChannel(200, 100, 1) == 200);
    CHECK(KPBlendBrushChannel(255, 0, 0.25f) == 63);  // truncated, not rounded
    CHECK(KPBlendBrushChannel(200, 100, 2.0f) == 44); // 400 - 100 = 300 wraps to 44, as the engine's bytes do
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails;
}

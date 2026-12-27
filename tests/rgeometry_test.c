// RGeometry: the ported geometry and blend helpers (FUN_0000db6c, FUN_001654ee, FUN_001655fc, FUN_001279f0,
// FUN_0016bcf0, FUN_0013c954).
#include <stdio.h>
#include <math.h>
#include "../src/Engine/RGeometry.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static int32_t pt(int x, int y)
{
    return (int32_t)((uint16_t)x | ((uint32_t)(uint16_t)y << 16));
}

int main(void)
{
    int16_t o[4];
    RScaleMap sm = {0.5f, 2.0f, 10.0f, -3.0f};
    int32_t c[2] = {pt(7, 4), pt(-5, 100)};
    RScaleMapRect(&sm, c, o);
    CHECK(o[0] == 14 && o[1] == 5 && o[2] == 8 &&
          o[3] == 197); // 3.5 + 10 + .5 = 14, 8 - 3 + .5 = 5.5 -> 5, -2.5 + 10 + .5 = 8, 200 - 3 + .5 -> 197
    RRectMap rm = {10, 20, 100, 200, 2.0f, 3.0f, 0.5f, 1.0f / 3.0f};
    int32_t d[2] = {pt(15, 24), pt(30, 30)};
    RRectMapForward(&rm, d, o);
    CHECK(o[0] == 110 && o[1] == 212 && o[2] == 140 && o[3] == 230);
    int32_t e[2] = {pt(110, 212), pt(140, 230)};
    RRectMapBack(&rm, e, o);
    CHECK(o[0] == 15 && o[1] == 24 && o[2] == 30 && o[3] == 30);

    // tint blend: half coverage of tint 200 over a pixel whose three channels are 100 gives the smaller of the two (the
    // pixel), full coverage of a darker tint gives the tint
    RTintBlend tb = {{50, 60, 70}, 1, 0, 1, 254.0f};
    uint32_t px = (100u << 24) | (100u << 16) | (100u << 8) | 0x7f;
    RTintBlendPixel(&tb, 254, &px, 0, 1); // mode 1: 254 / (1 * 254) = full
    CHECK(((px >> 8) & 0xff) == 50 && ((px >> 16) & 0xff) == 60 && (px >> 24) == 70 && (px & 0xff) == 0x7f);
    px = (100u << 24) | (100u << 16) | (100u << 8) | 0x7f;
    RTintBlend bright = {{250, 250, 250}, 1, 0, 1, 254.0f};
    RTintBlendPixel(&bright, 254, &px, 0, 1); // a brighter tint never lightens the pixel
    CHECK(((px >> 8) & 0xff) == 100 && ((px >> 16) & 0xff) == 100 && (px >> 24) == 100);
    px = (100u << 24) | (100u << 16) | (100u << 8);
    uint8_t mask = 0;
    RTintBlendPixel(&tb, 0, &px, &mask, 0); // mode 0, no coverage: amount 0
    CHECK(((px >> 8) & 0xff) == 100);
    RTintBlend noLimit = tb;
    noLimit.limit = 0;
    px = (100u << 24) | (100u << 16) | (100u << 8);
    RTintBlendPixel(&noLimit, 200, &px, 0, 0); // limit 0: amount 0
    CHECK(((px >> 8) & 0xff) == 100);
    px = (100u << 24) | (100u << 16) | (100u << 8);
    mask = 0xff;
    RTintBlend inv = tb;
    inv.maskInvert = 1;
    RTintBlendPixel(&inv, 254, &px, &mask,
                    0); // inverted mask 0: coverage 254 / (254 + 254) = half: 100 * .5 + 50 * .5 + .5 = 75
    CHECK(((px >> 8) & 0xff) == 75);

    // line fit through y = 2x + 1
    float pts[] = {0, 1, 1, 3, 2, 5, 3, 7};
    float a, s;
    RLineFit(pts, 0, 4, &a, &s);
    CHECK(fabsf(a - 1) < 1e-4f && fabsf(s - 2) < 1e-4f);
    RLineFit(pts, 1, 3, &a, &s);
    CHECK(fabsf(a - 1) < 1e-4f && fabsf(s - 2) < 1e-4f);
    float vert[] = {5, 0, 5, 1, 5, 9};
    RLineFit(vert, 0, 3, &a, &s);
    CHECK(s == 1048576.0f && a == 5.0f * -1048576.0f);

    float box[4];
    RCenteredBox(0x6400, 0x1400, 200, 100, box); // 100 x 20 (big endian words) in a 200 x 100 area
    CHECK(box[0] == 100 - 0 && box[1] == 50 && box[2] == 100 &&
          box[3] == 20);                         // 100 + 100 = 200 reaches the edge exactly: not moved
    RCenteredBox(0xc800, 0x3200, 200, 100, box); // 200 x 50: x moves back by 100, y by 0
    CHECK(box[0] == 0 && box[1] == 50 && box[2] == 200 && box[3] == 50);

    // HSB to RGB: the six primary sectors, grey, and the wrapped hue above 5/6
    float c3[3] = {0, 1, 1};
    RHsbToRgb(c3);
    CHECK(c3[0] == 1 && c3[1] == 0 && c3[2] == 0); // red
    float y3[3] = {1.0f / 6, 1, 1};
    RHsbToRgb(y3);
    CHECK(fabsf(y3[0] - 1) < 1e-5f && fabsf(y3[1] - 1) < 1e-5f && fabsf(y3[2]) < 1e-5f); // yellow
    float g3[3] = {2.0f / 6, 1, 1};
    RHsbToRgb(g3);
    CHECK(fabsf(g3[0]) < 1e-5f && g3[1] == 1 && fabsf(g3[2]) < 1e-5f); // green
    float cy[3] = {3.0f / 6, 1, 1};
    RHsbToRgb(cy);
    CHECK(fabsf(cy[0]) < 1e-5f && fabsf(cy[1] - 1) < 1e-5f && fabsf(cy[2] - 1) < 1e-5f); // cyan
    float bl[3] = {3.999f / 6, 1, 1};
    RHsbToRgb(bl);
    CHECK(fabsf(bl[0]) < 1e-2f && fabsf(bl[1]) < 1e-2f &&
          fabsf(bl[2] - 1) < 1e-5f); // blue (the original's sector ends just under 4)
    float fo[3] = {4.0f / 6, 1, 1};
    RHsbToRgb(fo);
    CHECK(fo[0] == 1 && fabsf(fo[1]) < 1e-5f &&
          fabsf(fo[2]) < 1e-5f); // and h * 6 = 4 starts the red to magenta sector, as the binary's branches read
    float mg[3] = {5.0f / 6, 1, 1};
    RHsbToRgb(mg);
    CHECK(fabsf(mg[0] - 1) < 1e-5f && fabsf(mg[1]) < 1e-5f && fabsf(mg[2] - 1) < 1e-5f); // magenta
    float gr[3] = {0.3f, 0, 0.4f};
    RHsbToRgb(gr);
    CHECK(gr[0] == 0.4f && gr[1] == 0.4f && gr[2] == 0.4f);
    float hf[3] = {0, 0.5f, 1};
    RHsbToRgb(hf);
    CHECK(hf[0] == 1 && hf[1] == 0.5f && hf[2] == 0.5f); // pink

    // strided scaling: every element of the run once, truncating (16 bit) or rounding (64 bit)
    int16_t s16[16];
    for (int i = 0; i < 16; i++)
        s16[i] = (int16_t)(i * 10 + 5);
    RScaleStrided16(s16, s16 + 16, 1, 0.5f);
    CHECK(s16[0] == 2 && s16[1] == 7 && s16[15] == 77);
    int64_t s64[8] = {5, 7, 9, -5, 100, 3, 1, 0};
    RScaleStrided64(s64, s64 + 8, 1, 0.5f);
    CHECK(s64[0] == 3 && s64[1] == 4 && s64[2] == 5 && s64[3] == -3 && s64[4] == 50 && s64[7] == 0);

    // ramps: pairs of equal values; one ramp, and the two part one that goes through mid
    float rp[8];
    RRampFill(rp, 8, 0, 4, 1, 0);
    CHECK(rp[0] == 0 && rp[1] == 0 && rp[2] == 1 && rp[3] == 1 && rp[6] == 3 && rp[7] == 3);
    RRampFill(rp, 8, 2, 6, 2, 0);
    CHECK(rp[0] == 2 && rp[1] == 2 && rp[2] == 1 && rp[6] == 3 && rp[7] == 3 && rp[4] == 0 && rp[5] == 0);
    printf(fails ? "%d failed\n" : "all passed\n", fails);
    return fails != 0;
}

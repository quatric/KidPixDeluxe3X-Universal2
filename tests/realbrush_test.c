#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/Effects/KPRealBrush.h"
#include "../src/Effects/KPConfig.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)

static double zero(void)
{
    return 0.0;
}
static double one(void)
{
    return 1.0;
}
#define W 16
#define H 16
static uint8_t canvas[H * W * 4];
static uint8_t *px(int x, int y)
{
    return canvas + (y * W + x) * 4;
}
static void fill(uint8_t v)
{
    memset(canvas, v, sizeof canvas);
}

int main(void)
{
    uint8_t pad[16];
    for (int i = 0; i < 16; i++)
        pad[i] = 254; // a solid 4x4 pad
    uint8_t red[3] = {200, 0, 0};
    KPRealBrushSettings s = {0};

    // plain stamp: full coverage, density 0 -> d = 254: the pad's rectangle turns the brush colour and is opaque
    fill(255);
    KPRealBrushStamp(canvas, W, H, W * 4, pad, 4, 4, 5, 5, &s, red, zero, NULL);
    CHECK(px(5, 5)[0] == 200 && px(5, 5)[1] == 0 && px(8, 8)[3] == 255 && px(4, 5)[1] == 255 && px(9, 5)[1] == 255);

    // density bias 2: d = 508, half the paint
    fill(0);
    s.densityBias = 2;
    KPRealBrushStamp(canvas, W, H, W * 4, pad, 4, 4, 5, 5, &s, red, zero, NULL);
    CHECK(px(6, 6)[0] == 100 && px(6, 6)[3] == 127);

    // shadow: black, offset right and down, mixed with 254 / (254 * bias) = 1 / bias
    fill(255);
    memset(&s, 0, sizeof s);
    s.shadowOffset = 2;
    s.shadowBias = 2;
    KPRealBrushStamp(canvas, W, H, W * 4, pad, 4, 4, 4, 4, &s, red, zero, NULL);
    CHECK(px(4, 4)[0] == 200);                     // the paint covers the pad itself
    CHECK(px(8, 8)[1] < 140 && px(8, 8)[1] > 120); // the shadow shows below and right of the paint, half black
    CHECK(px(6, 8)[1] < 140 && px(9, 6)[1] < 140 && px(10, 10)[1] == 255); // and nothing beyond the offset pad

    // glint: white, offset up and left; on a black page it lights the edge
    fill(0);
    for (int i = 3; i < W * H * 4; i += 4)
        canvas[i] = 255;
    memset(&s, 0, sizeof s);
    s.glintOffset = 1;
    s.glintBias = 2;
    KPRealBrushStamp(canvas, W, H, W * 4, pad, 4, 4, 6, 6, &s, red, zero, NULL);
    CHECK(px(5, 5)[1] > 120 && px(5, 5)[1] < 135); // the pad shifted by (-1, -1) lights this pixel half white
    CHECK(px(6, 6)[0] == 200 && px(6, 6)[1] == 0); // the paint covers the middle

    // zero shadow bias paints no shadow at all
    fill(255);
    memset(&s, 0, sizeof s);
    s.shadowOffset = 3;
    s.shadowBias = 0;
    KPRealBrushStamp(canvas, W, H, W * 4, pad, 4, 4, 2, 2, &s, red, zero, NULL);
    CHECK(px(6, 6)[1] == 255);

    // clipping at the picture edge and spatter (a random number above 0 skips the pixel)
    fill(255);
    memset(&s, 0, sizeof s);
    KPRealBrushStamp(canvas, W, H, W * 4, pad, 4, 4, -2, -2, &s, red, zero, NULL);
    CHECK(px(0, 0)[0] == 200 && px(1, 1)[0] == 200 && px(2, 2)[0] == 255);
    fill(255);
    s.spatter = 1;
    KPRealBrushStamp(canvas, W, H, W * 4, pad, 4, 4, 5, 5, &s, red, zero, NULL); // random 0 -> 0: every pixel painted
    CHECK(px(5, 5)[0] == 200);
    fill(255);
    KPRealBrushStamp(canvas, W, H, W * 4, pad, 4, 4, 5, 5, &s, red, one, NULL); // random 1 -> 1: no pixel painted
    CHECK(px(5, 5)[0] == 255);

    // dry-out: every 2nd touched pixel above the threshold loses 1 coverage; a pixel at the threshold keeps it
    {
        uint8_t worn[16];
        for (int i = 0; i < 16; i++)
            worn[i] = 100;
        worn[15] = 10; // at or below the threshold: never changes
        memset(&s, 0, sizeof s);
        s.dryOutRate = 2;
        s.dryOutThreshold = 10;
        unsigned counter = 0;
        fill(0);
        KPRealBrushStamp(canvas, W, H, W * 4, worn, 4, 4, 0, 0, &s, red, zero, &counter);
        CHECK(counter == 16); // every touched pixel counted
        int lowered = 0;
        for (int i = 0; i < 15; i++)
            lowered += worn[i] == 99;
        CHECK(lowered == 8 && worn[15] == 10); // pixels 0, 2, 4 ... 14 of the touched ones
        // with no counter (shadow and glint passes, or plain use) the pad stays as it is
        uint8_t keep[16];
        for (int i = 0; i < 16; i++)
            keep[i] = 100;
        KPRealBrushStamp(canvas, W, H, W * 4, keep, 4, 4, 0, 0, &s, red, zero, NULL);
        CHECK(keep[0] == 100);
    }
    // texture: factor (coverage + t * textureBias) / (d + 254); a texture of 0 changes nothing but the denominator. The
    // texture is stretched over the picture: a 2 x 2 one over 16 x 16 pixels has its texels 8 pixels across
    {
        uint8_t tex[4] = {0, 254, 0, 254}; // 2 x 2
        KPRealBrushSettings ts = {0};
        ts.textureBias = 1;
        fill(0);
        KPRealBrushSetTexture(tex, 2, 2, 0);
        KPRealBrushStamp(canvas, W, H, W * 4, pad, 4, 4, 0, 0, &ts, red, zero, NULL);
        KPRealBrushStamp(canvas, W, H, W * 4, pad, 4, 4, 8, 0, &ts, red, zero, NULL);
        CHECK(px(0, 0)[0] == 100 && px(1, 0)[0] == 100 &&
              px(8, 0)[0] == 200); // t 0: 254 / 508 of the colour; t 254: 508 / 508
        fill(0);
        KPRealBrushSetTexture(tex, 2, 2, 1); // inverted: 255 - t
        KPRealBrushStamp(canvas, W, H, W * 4, pad, 4, 4, 0, 0, &ts, red, zero, NULL);
        KPRealBrushStamp(canvas, W, H, W * 4, pad, 4, 4, 8, 0, &ts, red, zero, NULL);
        CHECK(px(0, 0)[0] == 200 && px(8, 0)[0] >= 99 && px(8, 0)[0] <= 101); // t 255 (clamped to 1) and t 1: 255 / 508
        KPRealBrushSetTexture(NULL, 0, 0, 0);
    }
    // settings from a config section, missing keys 0, keys case-insensitive
    KPConfig *c = KPConfigCreateWithText(
        "[CustomBrush12]\nbrushID = 1055\nspacing = 2\nshadowOffset = 4\nshadowBias = 20\nglintOffset = 4\nglintBias = 3\ndensityBias = 5\noscillation = 8\ndryOutRate = 10\n");
    KPRealBrushSettingsFromConfig(c, "CustomBrush12", &s);
    CHECK(s.textureBias == 1 && s.smearBias == 0);
    CHECK(s.brushID == 1055 && s.spacing == 2 && s.spatter == 0 && s.shadowOffset == 4 && s.shadowBias == 20 &&
          s.glintBias == 3 && s.densityBias == 5 && s.oscillation == 8 && s.dryOutRate == 10 && s.dryOutThreshold == 0);
    KPConfigFree(c);
    c = KPConfigCreateWithText("[Empty]\n");
    KPRealBrushSettingsFromConfig(c, "Empty", &s);
    CHECK(s.brushID == 1001 && s.spacing == 1 && s.densityBias == 1 && s.textureBias == 1 && s.spatter == 0 &&
          s.shadowOffset == 0 && s.oscillation == 0);
    KPConfigFree(c);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}

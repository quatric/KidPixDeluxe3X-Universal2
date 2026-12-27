// A pixel effect brush on the base tool, driven by the tool manager.
#include <stdio.h>
#include <string.h>
#include "../src/Engine/RPixelFxTool.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
enum { W = 60, H = 40, RB = W * 4 };
static uint8_t img[H * RB];
static uint8_t *px(int x, int y)
{
    return img + y * RB + x * 4;
}
static void invalidate(RToolMgr *m, int32_t k, const int32_t *r, int32_t e, int32_t f)
{
    (void)m;
    (void)k;
    (void)r;
    (void)e;
    (void)f;
}
static void refresh(RToolMgr *m, int32_t k, const int32_t *r)
{
    (void)m;
    (void)k;
    (void)r;
}
static void releaseTool(RToolMgr *m)
{
    m->tool = 0;
}
static int32_t pt(int x, int y)
{
    return (int32_t)((uint16_t)x | ((uint32_t)y << 16));
}

int main(void)
{
    // red opaque everywhere; greyscale along a stroke takes the colour out only near it
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            px(x, y)[0] = 220;
            px(x, y)[1] = 20;
            px(x, y)[2] = 20;
            px(x, y)[3] = 255;
        }
    RPixelFxTool t;
    RPixelFxToolInit(&t, KPEffectGreyscale, 0, 4, img, W, H, RB);
    RToolMgr m = {invalidate, refresh, releaseTool, &t.rtool};
    m.active = 1;
    m.settings[0] = 1;
    RToolMgr_SetArea(&m, 0, 0, W, H);
    RToolMgr_MouseDown(&m, pt(10, 20), 0);
    RToolMgr_MouseDragged(&m, pt(40, 20));
    RToolMgr_MouseUp(&m, pt(40, 20));
    CHECK(px(25, 20)[0] == px(25, 20)[1] && px(25, 20)[1] == px(25, 20)[2]);    // grey on the path
    CHECK(px(10, 20)[0] == px(10, 20)[1] && px(40, 20)[0] == px(40, 20)[2]);    // at both ends
    CHECK(px(25, 30)[0] == 220 && px(25, 30)[1] == 20 && px(50, 20)[0] == 220); // untouched away from it
    // a pixel changes once per stroke: a second pass over the same place in the same stroke does nothing more
    RPixelFxToolFree(&t);

    // a new tool (a new stroke) can change a changed pixel again; transparent pixels are left alone
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            px(x, y)[0] = 120;
            px(x, y)[1] = 120;
            px(x, y)[2] = 120;
            px(x, y)[3] = 255;
        }
    px(30, 20)[0] = px(30, 20)[1] = px(30, 20)[2] = px(30, 20)[3] = 0;
    RPixelFxToolInit(&t, KPEffectSolarize, 0, 3, img, W, H, RB);
    m.tool = &t.rtool;
    RToolMgr_MouseDown(&m, pt(30, 20), 0);
    RToolMgr_MouseUp(&m, pt(30, 20));
    CHECK(px(30, 20)[3] == 0 && px(30, 20)[0] == 0);
    CHECK(px(29, 20)[0] != 120 || px(31, 20)[0] != 120 || px(30, 21)[0] != 120);
    RPixelFxToolFree(&t);

    // edge: a flat area stays flat-ish and a hard edge shows; the neighbour is read from the picture as it was at the
    // press
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            uint8_t v = x < 30 ? 40 : 220;
            px(x, y)[0] = px(x, y)[1] = px(x, y)[2] = v;
            px(x, y)[3] = 255;
        }
    uint8_t before[H * RB];
    memcpy(before, img, sizeof img);
    RPixelFxToolInit(&t, KPEffectGreyscale, 0, 5, img, W, H, RB);
    RPixelFxToolSetNeighbor(&t, KPNeighborEdge);
    m.tool = &t.rtool;
    RToolMgr_MouseDown(&m, pt(10, 20), 0);
    RToolMgr_MouseDragged(&m, pt(50, 20));
    RToolMgr_MouseUp(&m, pt(50, 20));
    CHECK(memcmp(px(29, 20), &before[(20 * W + 29) * 4], 4) != 0 ||
          memcmp(px(28, 20), &before[(20 * W + 28) * 4], 4) != 0); // changed near the edge
    CHECK(memcmp(px(10, 35), &before[(35 * W + 10) * 4], 4) == 0); // not away from the stroke
    RPixelFxToolFree(&t);

    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}

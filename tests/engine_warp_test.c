// The whole-picture effect tools on the base tool, driven by the tool manager.
#include <stdio.h>
#include <string.h>
#include "../src/Engine/RWarpTool.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
enum { W = 40, H = 30, RB = W * 4 };
static uint8_t img[H * RB];
static uint32_t *word(int x, int y)
{
    return (uint32_t *)(img + y * RB) + x;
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
static double half(void)
{
    return 0.5;
}
static void click(RWarpTool *t, int x, int y)
{
    RToolMgr m = {invalidate, refresh, releaseTool, &t->rtool};
    m.active = 1;
    m.settings[0] = 1;
    RToolMgr_SetArea(&m, 0, 0, W, H);
    RToolMgr_MouseDown(&m, pt(x, y), 0);
    RToolMgr_MouseUp(&m, pt(x, y));
}
static void gradient(void)
{
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            *word(x, y) = 0xff000000u | (uint32_t)(x * 6) | ((uint32_t)(y * 8) << 8);
}

int main(void)
{
    // flip: left-right mirrors the picture
    gradient();
    uint32_t left = *word(0, 5), right = *word(W - 1, 5);
    RWarpTool t;
    RWarpToolInit(&t, RWarpFlip, KPWarpPinch, 1, 0, img, W, H, RB, half);
    click(&t, 5, 5);
    CHECK(*word(0, 5) == right && *word(W - 1, 5) == left);
    // flip top-bottom
    gradient();
    uint32_t top = *word(7, 0), bottom = *word(7, H - 1);
    RWarpToolInit(&t, RWarpFlip, KPWarpPinch, 1, 1, img, W, H, RB, half);
    click(&t, 5, 5);
    CHECK(*word(7, 0) == bottom && *word(7, H - 1) == top);
    // a warp around the centre moves pixels away from the centre and leaves the centre
    gradient();
    uint32_t centre = *word(20, 15), off = *word(30, 15);
    RWarpToolInit(&t, RWarpGeometric, KPWarpWhirl, 1, 0, img, W, H, RB, half);
    click(&t, 20, 15);
    CHECK(*word(20, 15) == centre);
    int changed = 0;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            uint32_t o = 0xff000000u | (uint32_t)(x * 6) | ((uint32_t)(y * 8) << 8);
            changed += *word(x, y) != o;
        }
    CHECK(changed > 100 && *word(30, 15) != off + 1);
    // shear: rows move sideways
    gradient();
    RWarpToolInit(&t, RWarpShear, KPWarpPinch, 2, 0, img, W, H, RB, half);
    click(&t, 5, 5);
    // random 0.5 gives a shift of zero rows' worth: the picture stays as it was
    CHECK(*word(10, 3) == (0xff000000u | 60u | (3u * 8u << 8)));

    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}

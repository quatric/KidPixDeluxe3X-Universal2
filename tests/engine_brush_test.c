// A real brush as a subclass of the reconstructed base tool, driven by the reconstructed tool manager, painting into a
// picture.
#include <stdio.h>
#include <string.h>
#include "../src/Engine/RRealBrushTool.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
enum { W = 80, H = 40, RB = W * 4 };
static uint8_t img[H * RB];
static uint8_t *px(int x, int y)
{
    return img + y * RB + x * 4;
}
static double zero(void)
{
    return 0;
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

static int hookCalls;
static void hook(RRealBrushTool *t, void *context)
{
    hookCalls++;
    t->offsetX = *(int *)context;
    t->offsetY = 1;
}

static void hookTests(void)
{
    // the per-stamp hook moves the pad, and a texture changes the blend
    static uint8_t pic[H * RB];
    memset(pic, 255, sizeof pic);
    uint8_t pad[16], red[3] = {200, 0, 0};
    memset(pad, 254, sizeof pad);
    KPRealBrushSettings s = {0};
    RRealBrushTool t;
    RRealBrushToolInit(&t, pic, W, H, RB, pad, 4, 4, &s, red, zero);
    int shift = 5;
    t.beforeStamp = hook;
    t.context = &shift;
    RToolMgr m = {invalidate, refresh, releaseTool, &t.rtool};
    m.active = 1;
    m.settings[0] = 1;
    RToolMgr_SetArea(&m, 0, 0, W, H);
    RToolMgr_MouseDown(&m, pt(20, 20), 0);
    RToolMgr_MouseUp(&m, pt(20, 20));
    CHECK(hookCalls == 1);
    CHECK(pic[(21 * W + 25) * 4 + 1] == 0 && pic[(20 * W + 20) * 4 + 1] == 255); // the pad's centre went to (25, 21)
    // a texture of zeros with textureBias 0 keeps the plain blend; a texture with the bias raises the factor
    memset(pic, 255, sizeof pic);
    static uint8_t tex[4] = {0, 0, 0, 0};
    t.beforeStamp = NULL;
    t.texture = tex;
    t.textureWidth = 2;
    t.textureHeight = 2;
    RToolMgr_MouseDown(&m, pt(40, 20), 0);
    RToolMgr_MouseUp(&m, pt(40, 20));
    CHECK(pic[(20 * W + 40) * 4 + 1] < 255);
}

int main(void)
{
    memset(img, 255, sizeof img);
    uint8_t pad[16], red[3] = {200, 0, 0};
    memset(pad, 254, sizeof pad); // a solid 4 x 4 pad
    KPRealBrushSettings s = {0};
    s.spacing = 2;
    RRealBrushTool brush;
    RRealBrushToolInit(&brush, img, W, H, RB, pad, 4, 4, &s, red, zero);
    RToolMgr m = {invalidate, refresh, releaseTool, &brush.rtool};
    m.active = 1;
    m.settings[0] = 1;
    RToolMgr_SetArea(&m, 0, 0, W, H);

    CHECK(RToolMgr_MouseDown(&m, pt(10, 20), 0) == 1);
    CHECK(px(10, 20)[0] == 200 && px(10, 20)[1] == 0); // the first pad is laid at the press (its centre is the point)
    CHECK(px(5, 20)[1] == 255);
    RToolMgr_MouseDragged(&m, pt(30, 20));
    for (int x = 10; x <= 30; x++)
        CHECK(px(x, 20)[1] == 0);                        // the walk painted the whole line
    CHECK(px(20, 16)[1] == 255 && px(20, 24)[1] == 255); // and not beside the pad's four rows
    CHECK(brush.x == 30 && brush.y == 20);
    RToolMgr_MouseDragged(&m, pt(30, 30));
    CHECK(px(30, 28)[1] == 0 && px(31, 35)[1] == 255);
    CHECK(RToolMgr_MouseUp(&m, pt(30, 30)) == 1 && !brush.base.active);
    // after the stroke a new press starts a new one
    CHECK(RToolMgr_MouseDown(&m, pt(60, 10), 0) == 1 && px(60, 10)[1] == 0);
    CHECK(RToolMgr_KeyDown(&m, pt(60, 10), 0x1b) == 1 && !brush.base.active);

    hookTests();
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}

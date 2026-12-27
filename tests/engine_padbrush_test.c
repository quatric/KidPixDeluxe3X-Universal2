// Blur and smear as subclasses of the base tool, driven by the tool manager.
#include <stdio.h>
#include <string.h>
#include "../src/Engine/RPadBrushTool.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
enum { W = 80, H = 60, RB = W * 4 };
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
static void halves(void) // left half white, right half black
{
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            uint8_t v = x < 40 ? 255 : 0;
            px(x, y)[0] = px(x, y)[1] = px(x, y)[2] = v;
            px(x, y)[3] = 255;
        }
}
static void stroke(RToolMgr *m, int x0, int y0, int x1, int y1)
{
    RToolMgr_MouseDown(m, pt(x0, y0), 0);
    RToolMgr_MouseDragged(m, pt(x1, y1));
    RToolMgr_MouseUp(m, pt(x1, y1));
}

int main(void)
{
    uint8_t pad[8 * 8];
    memset(pad, 255, sizeof pad);
    RPadBrushTool t;
    RToolMgr m = {invalidate, refresh, releaseTool, 0};
    m.active = 1;
    m.settings[0] = 1;
    RToolMgr_SetArea(&m, 0, 0, W, H);

    // blur: the hard edge at x = 40 softens along the stroke, nothing changes far from it
    halves();
    RPadBrushToolInit(&t, RPadBrushBlur, img, W, H, RB, pad, 8, 8);
    m.tool = &t.rtool;
    stroke(&m, 30, 30, 50, 30);
    CHECK(px(39, 30)[0] < 255 || px(40, 30)[0] > 0);
    CHECK(px(10, 30)[0] == 255 && px(70, 30)[0] == 0 && px(39, 10)[0] == 255);
    RPadBrushToolFree(&t);

    // smear: the paint under the square is carried along: dragging from the white side across the edge pulls white into
    // the black
    halves();
    memset(pad, 127, sizeof pad);
    RPadBrushToolInit(&t, RPadBrushSmear, img, W, H, RB, pad, 8, 8);
    m.tool = &t.rtool;
    stroke(&m, 30, 30, 50, 30);
    CHECK(px(44, 30)[0] > 0); // white dragged into the black half
    CHECK(px(70, 30)[0] == 0 && px(10, 10)[0] == 255 && px(60, 45)[0] == 0);
    RPadBrushToolFree(&t);

    // extrusion: the pad in the colour with a shadow below and to the right
    memset(img, 255, sizeof img);
    uint8_t solid[16], glint[16], blue[3] = {0, 0, 200};
    memset(solid, 254, sizeof solid);
    memset(glint, 0, sizeof glint);
    RPadBrushToolInit(&t, RPadBrushExtrusion, img, W, H, RB, solid, 4, 4);
    RPadBrushToolSetExtrusion(&t, glint, 4, 4, 1, blue);
    m.tool = &t.rtool;
    stroke(&m, 20, 30, 40, 30);
    CHECK(px(30, 30)[0] == 0 && px(30, 30)[2] == 200); // the colour along the stroke
    CHECK(px(30, 33)[0] < 255 || px(30, 34)[0] < 255); // the shadow beyond the pad's rows
    CHECK(px(30, 20)[0] == 255 && px(50, 30)[0] == 255);
    RPadBrushToolFree(&t);

    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}

// The drag-box tool on the base tool, driven by the tool manager: press, drags and release give one commit with the two
// corners.
#include <stdio.h>
#include "../src/Engine/RDragTool.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static int commits, sx, sy, ex, ey;
static void commit(RDragTool *t, void *ctx)
{
    (void)ctx;
    commits++;
    sx = t->startX;
    sy = t->startY;
    ex = t->currentX;
    ey = t->currentY;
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
    RDragTool t;
    RDragToolInit(&t, commit, 0);
    RToolMgr m = {invalidate, refresh, releaseTool, &t.rtool};
    m.active = 1;
    m.settings[0] = 1;
    RToolMgr_SetArea(&m, 0, 0, 200, 200);
    RToolMgr_MouseDown(&m, pt(20, 30), 0);
    CHECK(commits == 0 && t.startX == 20 && t.startY == 30);
    RToolMgr_MouseDragged(&m, pt(60, 80));
    CHECK(commits == 0 && t.currentX == 60 && t.currentY == 80);
    RToolMgr_MouseDragged(&m, pt(90, 120));
    RToolMgr_MouseUp(&m, pt(100, 130));
    CHECK(commits == 1 && sx == 20 && sy == 30 && ex == 100 && ey == 130);
    // Escape cancels: no commit
    RToolMgr_MouseDown(&m, pt(5, 5), 0);
    RToolMgr_KeyDown(&m, pt(5, 5), 0x1b);
    CHECK(commits == 1);
    // a click commits an empty box
    RToolMgr_MouseDown(&m, pt(40, 40), 0);
    RToolMgr_MouseUp(&m, pt(40, 40));
    CHECK(commits == 2 && sx == ex && sy == ey);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}

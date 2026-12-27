// The timer tool on the base tool: start at the press, ticks while the stroke lasts, stop at the release or at Escape.
#include <stdio.h>
#include "../src/Engine/RTimerTool.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)
static int starts, ticks, stops, px, py;
static void start(void *c, int x, int y)
{
    (void)c;
    starts++;
    px = x;
    py = y;
}
static void tick(void *c)
{
    (void)c;
    ticks++;
}
static void stop(void *c)
{
    (void)c;
    stops++;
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

static int lingerLeft;
static bool lingers(void *c)
{
    (void)c;
    return lingerLeft > 0;
}
int main(void)
{
    RTimerTool t;
    RTimerToolInit(&t, start, tick, stop, 0);
    RToolMgr m = {invalidate, refresh, releaseTool, &t.rtool};
    m.active = 1;
    m.settings[0] = 1;
    RToolMgr_SetArea(&m, 0, 0, 100, 100);
    RToolMgr_Idle(&m);
    CHECK(ticks == 0); // no stroke, no ticks
    RToolMgr_MouseDown(&m, pt(30, 40), 0);
    CHECK(starts == 1 && px == 30 && py == 40);
    RToolMgr_Idle(&m);
    RToolMgr_Idle(&m);
    RToolMgr_Idle(&m);
    CHECK(ticks == 3);
    RToolMgr_MouseUp(&m, pt(30, 40));
    CHECK(stops == 1);
    RToolMgr_Idle(&m);
    CHECK(ticks == 3); // the stroke is over
    RToolMgr_MouseDown(&m, pt(10, 10), 0);
    RToolMgr_KeyDown(&m, pt(10, 10), 0x1b);
    CHECK(stops == 2);
    // a lingering tool keeps its ticks after the release while it says so
    t.lingers = lingers;
    lingerLeft = 2;
    RToolMgr_MouseDown(&m, pt(20, 20), 0);
    RToolMgr_MouseUp(&m, pt(20, 20));
    int before = ticks;
    RToolMgr_Idle(&m);
    lingerLeft--;
    RToolMgr_Idle(&m);
    lingerLeft--;
    RToolMgr_Idle(&m);
    CHECK(ticks == before + 2);
    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}

// The reconstructed tool manager driving the reconstructed base tool: a press, drags and a release become the segments
// of a stroke.
#include <stdio.h>
#include <string.h>
#include "../src/Engine/RToolMgr.h"
#include "../src/Engine/RToolBase.h"
static int fails;
#define CHECK(c)                                                                                                       \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                                                \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)

static int segments, totalDx, totalDy;
static void segment(RToolBase *self, int16_t dx, int16_t dy, void *arg)
{
    (void)self;
    (void)arg;
    segments++;
    totalDx += dx;
    totalDy += dy;
}

// What a stroking tool does with slot 9 (the base class just turns the point into one segment): walk from the last
// point to the new one.
static void walk(RToolBase *self, int32_t p, void *arg)
{
    int16_t from[2] = {self->lastX, self->lastY}, to[2] = {(int16_t)p, (int16_t)(p >> 16)};
    RToolBaseStrokeLine(self, from, to, arg, 0);
}
static RToolBase *base(RTool *t)
{
    return (RToolBase *)t->userData;
}
static void begin(RTool *t, int32_t p, void *port, const int32_t s[5])
{
    (void)port;
    float f[5];
    for (int i = 0; i < 5; i++)
        f[i] = (float)s[i];
    RToolBaseBegin(base(t), p, f);
}
static void moved(RTool *t, int32_t p, void *port)
{
    RToolBaseMoveTo(base(t), p, port);
}
static void updateSound(RTool *t, int32_t p)
{
    RToolBaseUpdateSounds(base(t), p);
}
static bool end(RTool *t, int32_t p, void *port)
{
    RToolBaseMoveTo(base(t), p, port);
    base(t)->active = 0;
    return true;
}
static bool wants(RTool *t)
{
    (void)t;
    return true;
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
    RToolBase tool;
    RToolBaseInit(&tool);
    static RToolBaseOps ops;
    ops = kRToolBaseOps;
    ops.segment = segment;
    ops.pointMoved = walk;
    tool.ops = &ops;
    tool.spacing = 1;
    RTool adapter = {0};
    adapter.userData = &tool;
    adapter.begin = begin;
    adapter.moved = moved;
    adapter.updateSound = updateSound;
    adapter.end = end;
    adapter.wantsStroke = wants;
    RToolMgr m = {invalidate, refresh, releaseTool, &adapter};
    m.active = 1;
    m.settings[0] = 2; // pen size index 2 of the settings the manager holds
    RToolMgr_SetArea(&m, 0, 0, 640, 480);

    CHECK(RToolMgr_MouseDown(&m, pt(100, 100), 0) == 1);
    CHECK(tool.active == 1 && tool.lastX == 100 && tool.lastY == 100 && RToolMgr_StrokeInProgress(&m));
    RToolMgr_MouseDragged(&m, pt(110, 100));
    CHECK(segments > 0 && totalDx == 10 && totalDy == 0);
    RToolMgr_MouseDragged(&m, pt(110, 120));
    CHECK(totalDx == 10 && totalDy == 20);
    int before = segments;
    RToolMgr_MouseDragged(&m, pt(110, 120)); // the same point again: no segment
    CHECK(segments == before);
    CHECK(RToolMgr_MouseUp(&m, pt(115, 125)) == 1);
    CHECK(tool.active == 0 && totalDx == 15 && totalDy == 25 && !RToolMgr_StrokeInProgress(&m));

    printf(fails ? "%d failures\n" : "all passed\n", fails);
    return fails != 0;
}

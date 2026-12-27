#include <string.h>
#include "RPathTool.h"

static RPathTool *pathOf(RTool *r)
{
    return (RPathTool *)r->userData;
}
static RToolBase *baseOf(RTool *r)
{
    return (RToolBase *)r->userData;
}

static void add(RPathTool *t, int x, int y)
{
    if (t->count >= RPATH_MAX) {
        if (!t->step) return;
        t->x[0] = t->x[t->count - 1];
        t->y[0] = t->y[t->count - 1]; // a trail goes on: keep the last vertex as the start
        t->count = 1;
    }
    if (t->count == 0) {
        t->left = t->right = x;
        t->top = t->bottom = y;
    }
    if (x < t->left) t->left = x;
    if (x > t->right) t->right = x;
    if (y < t->top) t->top = y;
    if (y > t->bottom) t->bottom = y;
    t->x[t->count] = x;
    t->y[t->count] = y;
    t->count++;
    if (t->step) t->step(t, t->context);
}

static void started(RToolBase *b)
{
    RPathTool *t = (RPathTool *)b;
    t->count = 0;
    add(t, b->lastX, b->lastY);
}

static bool wants(RTool *r)
{
    (void)r;
    return true;
}
static void begin(RTool *r, int32_t p, void *port, const int32_t s[5])
{
    (void)port;
    float f[5];
    for (int i = 0; i < 5; i++)
        f[i] = (float)s[i];
    RToolBaseBegin(baseOf(r), p, f);
}
static void moved(RTool *r, int32_t p, void *port)
{
    (void)port;
    add(pathOf(r), (int16_t)p, (int16_t)(p >> 16));
}
static void updateSound(RTool *r, int32_t p)
{
    RToolBaseUpdateSounds(baseOf(r), p);
}
static bool end(RTool *r, int32_t p, void *port)
{
    RPathTool *t = pathOf(r);
    moved(r, p, port);
    t->base.active = 0;
    if (t->commit) t->commit(t, t->context);
    return true;
}
static void cancel(RTool *r, int32_t p, void *port)
{
    (void)p;
    (void)port;
    baseOf(r)->active = 0;
}

void RPathToolInit(RPathTool *t, void (*commit)(RPathTool *tool, void *context), void *context)
{
    memset(t, 0, sizeof *t);
    RToolBaseInit(&t->base);
    static RToolBaseOps ops;
    ops = kRToolBaseOps;
    ops.started = started;
    t->base.ops = &ops;
    t->commit = commit;
    t->context = context;
    t->rtool.userData = t;
    t->rtool.wantsStroke = wants;
    t->rtool.begin = begin;
    t->rtool.moved = moved;
    t->rtool.updateSound = updateSound;
    t->rtool.end = end;
    t->rtool.cancel = cancel;
}

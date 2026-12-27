#include <string.h>
#include "RDragTool.h"

static RDragTool *self(RToolBase *b)
{
    return (RDragTool *)b;
}

static void started(RToolBase *b)
{
    RDragTool *t = self(b);
    t->startX = t->currentX = b->lastX;
    t->startY = t->currentY = b->lastY;
}

static RToolBase *baseOf(RTool *r)
{
    return (RToolBase *)r->userData;
}
static RDragTool *dragOf(RTool *r)
{
    return (RDragTool *)r->userData;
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
    dragOf(r)->currentX = (int16_t)p;
    dragOf(r)->currentY = (int16_t)(p >> 16);
}
static void updateSound(RTool *r, int32_t p)
{
    RToolBaseUpdateSounds(baseOf(r), p);
}
static bool end(RTool *r, int32_t p, void *port)
{
    moved(r, p, port);
    RDragTool *t = dragOf(r);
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

void RDragToolInit(RDragTool *t, void (*commit)(RDragTool *tool, void *context), void *context)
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

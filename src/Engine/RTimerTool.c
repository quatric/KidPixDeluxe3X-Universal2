#include <string.h>
#include "RTimerTool.h"

static RTimerTool *timerOf(RTool *r)
{
    return (RTimerTool *)r->userData;
}
static RToolBase *baseOf(RTool *r)
{
    return (RToolBase *)r->userData;
}

static void started(RToolBase *b)
{
    RTimerTool *t = (RTimerTool *)b;
    if (t->start) t->start(t->context, b->lastX, b->lastY);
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
    (void)r;
    (void)p;
    (void)port;
}
static void updateSound(RTool *r, int32_t p)
{
    RToolBaseUpdateSounds(baseOf(r), p);
}
static void finish(RTimerTool *t)
{
    t->base.active = 0;
    if (t->stop) t->stop(t->context);
}
static bool end(RTool *r, int32_t p, void *port)
{
    (void)p;
    (void)port;
    finish(timerOf(r));
    return true;
}
static void cancel(RTool *r, int32_t p, void *port)
{
    (void)p;
    (void)port;
    finish(timerOf(r));
}
static bool lingering(RTool *r)
{
    RTimerTool *t = timerOf(r);
    return t->lingers && t->lingers(t->context);
}
static void idle(RTool *r)
{
    RTimerTool *t = timerOf(r);
    if (t->tick) t->tick(t->context);
}

void RTimerToolInit(RTimerTool *t, void (*start)(void *, int, int), void (*tick)(void *), void (*stop)(void *),
                    void *context)
{
    memset(t, 0, sizeof *t);
    RToolBaseInit(&t->base);
    static RToolBaseOps ops;
    ops = kRToolBaseOps;
    ops.started = started;
    t->base.ops = &ops;
    t->start = start;
    t->tick = tick;
    t->stop = stop;
    t->context = context;
    t->rtool.userData = t;
    t->rtool.wantsStroke = wants;
    t->rtool.begin = begin;
    t->rtool.moved = moved;
    t->rtool.updateSound = updateSound;
    t->rtool.end = end;
    t->rtool.cancel = cancel;
    t->rtool.lingering = lingering;
    t->rtool.idle = idle;
}

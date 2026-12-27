#include <stdlib.h>
#include <string.h>
#include "RWarpTool.h"

static RWarpTool *self(RToolBase *b)
{
    return (RWarpTool *)b;
}

static void started(RToolBase *b)
{
    RWarpTool *t = self(b);
    size_t bytes = t->rowBytes * (size_t)t->height, rowWords = t->rowBytes / 4;
    uint32_t *copy = malloc(bytes);
    if (!copy) return;
    memcpy(copy, t->pixels, bytes);
    uint32_t *dst = (uint32_t *)t->pixels;
    if (t->kind == RWarpShear)
        KPShearImage(copy, dst, t->width, t->height, rowWords, t->strength, t->alternate, t->random01);
    else if (t->kind == RWarpFlip)
        KPFlipImage(copy, dst, t->width, t->height, rowWords, t->alternate);
    else
        KPWarpImage(copy, dst, t->width, t->height, rowWords, t->warp, t->strength, t->alternate, b->lastX, b->lastY,
                    0);
    free(copy);
}

static RToolBase *baseOf(RTool *r)
{
    return (RToolBase *)r->userData;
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
    (void)p;
    (void)port;
    (void)r;
}
static void updateSound(RTool *r, int32_t p)
{
    RToolBaseUpdateSounds(baseOf(r), p);
}
static bool end(RTool *r, int32_t p, void *port)
{
    (void)p;
    (void)port;
    baseOf(r)->active = 0;
    return true;
}
static void cancel(RTool *r, int32_t p, void *port)
{
    (void)p;
    (void)port;
    baseOf(r)->active = 0;
}

void RWarpToolInit(RWarpTool *t, RWarpKind kind, KPWarp warp, int strength, int alternate, uint8_t *pixels, int width,
                   int height, size_t rowBytes, double (*random01)(void))
{
    memset(t, 0, sizeof *t);
    RToolBaseInit(&t->base);
    static RToolBaseOps ops;
    ops = kRToolBaseOps;
    ops.started = started;
    t->base.ops = &ops;
    t->kind = kind;
    t->warp = warp;
    t->strength = strength;
    t->alternate = alternate;
    t->pixels = pixels;
    t->width = width;
    t->height = height;
    t->rowBytes = rowBytes;
    t->random01 = random01;
    t->rtool.userData = &t->base;
    t->rtool.wantsStroke = wants;
    t->rtool.begin = begin;
    t->rtool.moved = moved;
    t->rtool.updateSound = updateSound;
    t->rtool.end = end;
    t->rtool.cancel = cancel;
}

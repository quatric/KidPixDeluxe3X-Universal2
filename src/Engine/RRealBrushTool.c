#include <string.h>
#include "RRealBrushTool.h"

static RRealBrushTool *self(RToolBase *b)
{
    return (RRealBrushTool *)b;
}

static void stamp(RRealBrushTool *t)
{
    t->offsetX = t->offsetY = 0;
    if (t->beforeStamp) t->beforeStamp(t, t->context);
    KPRealBrushSetTexture(t->texture, t->textureWidth, t->textureHeight, t->textureInvert);
    KPRealBrushStamp(t->pixels, t->width, t->height, t->rowBytes, t->pad, t->padWidth, t->padHeight,
                     t->x - t->padWidth / 2 + t->offsetX, t->y - t->padHeight / 2 + t->offsetY, &t->settings, t->rgb,
                     t->random01, &t->dryCounter);
    KPRealBrushSetTexture(NULL, 0, 0, 0);
}

// slot 19: the stroke walk reached a new position
static void segment(RToolBase *b, int16_t dx, int16_t dy, void *arg)
{
    (void)arg;
    RRealBrushTool *t = self(b);
    t->x += dx;
    t->y += dy;
    stamp(t);
}

// slot 9: from the last point to the new one
static void pointMoved(RToolBase *b, int32_t point, void *arg)
{
    int16_t from[2] = {b->lastX, b->lastY}, to[2] = {(int16_t)point, (int16_t)(point >> 16)};
    RToolBaseStrokeLine(b, from, to, arg, 0);
}

// slot 35: the stroke has started at (lastX, lastY)
static void started(RToolBase *b)
{
    RRealBrushTool *t = self(b);
    t->x = b->lastX;
    t->y = b->lastY;
    t->dryCounter = 0;
    stamp(t);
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
    RToolBaseMoveTo(baseOf(r), p, port);
}
static void updateSound(RTool *r, int32_t p)
{
    RToolBaseUpdateSounds(baseOf(r), p);
}
static bool end(RTool *r, int32_t p, void *port)
{
    RToolBaseMoveTo(baseOf(r), p, port);
    baseOf(r)->active = 0;
    return true;
}
static void cancel(RTool *r, int32_t p, void *port)
{
    (void)p;
    (void)port;
    baseOf(r)->active = 0;
}

void RRealBrushToolInit(RRealBrushTool *t, uint8_t *pixels, int width, int height, size_t rowBytes, uint8_t *pad,
                        int padWidth, int padHeight, const KPRealBrushSettings *settings, const uint8_t rgb[3],
                        double (*random01)(void))
{
    memset(t, 0, sizeof *t);
    RToolBaseInit(&t->base);
    static RToolBaseOps ops;
    ops = kRToolBaseOps;
    ops.segment = segment;
    ops.pointMoved = pointMoved;
    ops.started = started;
    t->base.ops = &ops;
    t->base.spacing = settings->spacing > 0 ? (uint16_t)settings->spacing : 1;
    t->settings = *settings;
    t->pad = pad;
    t->padWidth = padWidth;
    t->padHeight = padHeight;
    memcpy(t->rgb, rgb, 3);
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

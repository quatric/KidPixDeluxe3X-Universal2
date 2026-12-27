#include <stdlib.h>
#include <string.h>
#include "RPadBrushTool.h"
#include "../Effects/KPBlurBrush.h"
#include "../Effects/KPSmearBrush.h"
#include "../Effects/KPExtrusionBrush.h"

static RPadBrushTool *self(RToolBase *b)
{
    return (RPadBrushTool *)b;
}

static void stampAt(RPadBrushTool *t)
{
    int left = t->x - t->padWidth / 2, top = t->y - t->padHeight / 2;
    if (t->kind == RPadBrushExtrusion)
        KPExtrusionBrushStamp(t->pixels, t->width, t->height, t->rowBytes, t->pad, t->padWidth, t->padHeight, t->glint,
                              t->glintWidth, t->glintHeight, t->glintOffset, t->rgb, left, top);
    else
        KPBlurBrushStamp(t->pixels, t->width, t->height, t->rowBytes, t->pad, t->padWidth, t->padHeight, left, top);
}

static void segment(RToolBase *b, int16_t dx, int16_t dy, void *arg)
{
    (void)arg;
    RPadBrushTool *t = self(b);
    if (t->kind != RPadBrushSmear) {
        t->x += dx;
        t->y += dy;
        stampAt(t);
    } else {
        KPSmearBrushStep(t->pixels, t->width, t->height, t->rowBytes, t->carry, t->pad, t->padWidth, t->padHeight,
                         t->pen, &t->left, &t->top, dx, dy);
    }
}

static void pointMoved(RToolBase *b, int32_t point, void *arg)
{
    int16_t from[2] = {b->lastX, b->lastY}, to[2] = {(int16_t)point, (int16_t)(point >> 16)};
    RToolBaseStrokeLine(b, from, to, arg, 0);
}

static void started(RToolBase *b)
{
    RPadBrushTool *t = self(b);
    t->x = b->lastX;
    t->y = b->lastY;
    if (t->kind != RPadBrushSmear) {
        stampAt(t);
    } else {
        KPSmearBrushReset(t->carry, t->pen);
        t->left = t->x - t->pen / 2;
        t->top = t->y - t->pen / 2;
    }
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

void RPadBrushToolInit(RPadBrushTool *t, RPadBrushKind kind, uint8_t *pixels, int width, int height, size_t rowBytes,
                       const uint8_t *pad, int padWidth, int padHeight)
{
    memset(t, 0, sizeof *t);
    RToolBaseInit(&t->base);
    static RToolBaseOps ops;
    ops = kRToolBaseOps;
    ops.segment = segment;
    ops.pointMoved = pointMoved;
    ops.started = started;
    t->base.ops = &ops;
    t->base.spacing = kind == RPadBrushBlur
                          ? 1
                          : 2; // [BlurBrush] spacing default 1, [SmearBrush] spacing = 2, extrusion every 2 pixels
    t->kind = kind;
    t->pixels = pixels;
    t->width = width;
    t->height = height;
    t->rowBytes = rowBytes;
    t->pad = pad;
    t->padWidth = padWidth;
    t->padHeight = padHeight;
    t->pen = padWidth > padHeight ? padWidth : padHeight;
    if (kind == RPadBrushSmear) t->carry = malloc((size_t)t->pen * (size_t)t->pen * 4);
    t->rtool.userData = &t->base;
    t->rtool.wantsStroke = wants;
    t->rtool.begin = begin;
    t->rtool.moved = moved;
    t->rtool.updateSound = updateSound;
    t->rtool.end = end;
    t->rtool.cancel = cancel;
}

void RPadBrushToolSetExtrusion(RPadBrushTool *t, const uint8_t *glint, int gw, int gh, int offset, const uint8_t rgb[3])
{
    t->glint = glint;
    t->glintWidth = gw;
    t->glintHeight = gh;
    t->glintOffset = offset;
    memcpy(t->rgb, rgb, 3);
}

void RPadBrushToolFree(RPadBrushTool *t)
{
    free(t->carry);
    t->carry = NULL;
}

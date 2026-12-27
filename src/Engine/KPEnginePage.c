#include <stdlib.h>
#include <string.h>
#include "KPEnginePage.h"

static void noInvalidate(RToolMgr *m, int32_t k, const int32_t *r, int32_t e, int32_t f)
{
    (void)m;
    (void)k;
    (void)r;
    (void)e;
    (void)f;
}
static void noRefresh(RToolMgr *m, int32_t k, const int32_t *r)
{
    (void)m;
    (void)k;
    (void)r;
}
static void releaseTool(RToolMgr *m)
{
    m->tool = NULL;
}
static int32_t pack(int x, int y)
{
    return (int32_t)((uint16_t)x | ((uint32_t)(uint16_t)y << 16));
}

void KPEnginePageInit(KPEnginePage *p, uint8_t *pixels, int width, int height, size_t rowBytes)
{
    memset(p, 0, sizeof *p);
    p->pixels = pixels;
    p->width = width;
    p->height = height;
    p->rowBytes = rowBytes;
    p->manager.invalidate = noInvalidate;
    p->manager.refresh = noRefresh;
    p->manager.releaseTool = releaseTool;
    p->manager.active = 1;
    p->manager.settings[0] = 1;
    RToolMgr_SetArea(&p->manager, 0, 0, (int16_t)width, (int16_t)height);
}

void KPEnginePageFree(KPEnginePage *p)
{
    RPadBrushToolFree(&p->padBrush);
    RPixelFxToolFree(&p->pixelFx);
    free(p->pad);
    free(p->padOriginal);
    p->pad = p->padOriginal = NULL;
}

void KPEnginePageSetRealBrush(KPEnginePage *p, const uint8_t *pad, int pw, int ph, const KPRealBrushSettings *s,
                              const uint8_t rgb[3], double (*random01)(void))
{
    KPEnginePageFree(p);
    size_t n = (size_t)pw * (size_t)ph;
    p->pad = malloc(n);
    p->padOriginal = malloc(n);
    memcpy(p->pad, pad, n);
    memcpy(p->padOriginal, pad, n);
    p->padSize = (int)n;
    RRealBrushToolInit(&p->brush, p->pixels, p->width, p->height, p->rowBytes, p->pad, pw, ph, s, rgb, random01);
    p->manager.tool = &p->brush.rtool;
}

void KPEnginePageSetPadBrush(KPEnginePage *p, RPadBrushKind kind, const uint8_t *pad, int pw, int ph)
{
    KPEnginePageFree(p);
    memset(&p->padBrush, 0, sizeof p->padBrush);
    RPadBrushToolInit(&p->padBrush, kind, p->pixels, p->width, p->height, p->rowBytes, pad, pw, ph);
    p->manager.tool = &p->padBrush.rtool;
}

void KPEnginePageSetPixelFx(KPEnginePage *p, KPEffect effect, int alternate, int radius)
{
    KPEnginePageFree(p);
    memset(&p->pixelFx, 0, sizeof p->pixelFx);
    RPixelFxToolInit(&p->pixelFx, effect, alternate, radius, p->pixels, p->width, p->height, p->rowBytes);
    p->manager.tool = &p->pixelFx.rtool;
}

void KPEnginePageSetNeighborFx(KPEnginePage *p, KPNeighborEffect effect, int radius)
{
    KPEnginePageSetPixelFx(p, KPEffectGreyscale, 0, radius);
    RPixelFxToolSetNeighbor(&p->pixelFx, effect);
}

void KPEnginePageSetWarp(KPEnginePage *p, RWarpKind kind, KPWarp warp, int strength, int alternate,
                         double (*random01)(void))
{
    KPEnginePageFree(p);
    RWarpToolInit(&p->warp, kind, warp, strength, alternate, p->pixels, p->width, p->height, p->rowBytes, random01);
    p->manager.tool = &p->warp.rtool;
}

void KPEnginePageSetDrag(KPEnginePage *p, void (*commit)(RDragTool *tool, void *context), void *context)
{
    KPEnginePageFree(p);
    RDragToolInit(&p->drag, commit, context);
    p->manager.tool = &p->drag.rtool;
}

void KPEnginePageSetPath(KPEnginePage *p, void (*commit)(RPathTool *tool, void *context), void *context)
{
    KPEnginePageFree(p);
    RPathToolInit(&p->path, commit, context);
    p->manager.tool = &p->path.rtool;
}

void KPEnginePageSetPathStep(KPEnginePage *p, void (*step)(RPathTool *tool, void *context))
{
    p->path.step = step;
}

void KPEnginePageSetTimer(KPEnginePage *p, void (*start)(void *, int, int), void (*tick)(void *), void (*stop)(void *),
                          void *context)
{
    KPEnginePageFree(p);
    RTimerToolInit(&p->timer, start, tick, stop, context);
    p->manager.tool = &p->timer.rtool;
}

void KPEnginePageSetLingers(KPEnginePage *p, bool (*lingers)(void *context))
{
    p->timer.lingers = lingers;
}

void KPEnginePageIdle(KPEnginePage *p)
{
    RToolMgr_Idle(&p->manager);
}

void KPEnginePageMouseDown(KPEnginePage *p, int x, int y)
{
    if (!p->manager.tool) return;
    if (p->pad && p->manager.tool == &p->brush.rtool) memcpy(p->pad, p->padOriginal, (size_t)p->padSize);
    RToolMgr_MouseDown(&p->manager, pack(x, y), 0);
}

void KPEnginePageMouseDragged(KPEnginePage *p, int x, int y)
{
    RToolMgr_MouseDragged(&p->manager, pack(x, y));
}
void KPEnginePageMouseUp(KPEnginePage *p, int x, int y)
{
    RToolMgr_MouseUp(&p->manager, pack(x, y));
}

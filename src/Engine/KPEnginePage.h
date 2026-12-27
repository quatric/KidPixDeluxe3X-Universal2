// A minimal page for the reconstructed engine: it owns the picture, the tool manager and the current tool, and turns
// the host's mouse events into the manager's messages (the original's page does this through its window and event
// classes). Coordinates are picture pixels, row 0 on top. Only the real brush is available as a tool so far.
#ifndef KPENGINEPAGE_H
#define KPENGINEPAGE_H
#include "RRealBrushTool.h"
#include "RPadBrushTool.h"
#include "RPixelFxTool.h"
#include "RWarpTool.h"
#include "RDragTool.h"
#include "RTimerTool.h"
#include "RPathTool.h"

typedef struct {
    uint8_t *pixels; // 4 bytes per pixel, not owned
    int width, height;
    size_t rowBytes;
    RToolMgr manager;
    RRealBrushTool brush;
    RTimerTool timer;       // a timer tool when one is current
    RPathTool path;         // the path-recording tool when it is current
    RDragTool drag;         // the drag-box tool when it is current
    RWarpTool warp;         // a whole-picture effect tool when one is current
    RPixelFxTool pixelFx;   // a per-pixel effect brush when one is current
    RPadBrushTool padBrush; // the blur or smear tool when one of them is current
    uint8_t *pad;           // the brush pad in use (owned copy: the stamp wears it down) and the pristine one
    uint8_t *padOriginal;
    int padSize;
} KPEnginePage;

void KPEnginePageInit(KPEnginePage *page, uint8_t *pixels, int width, int height, size_t rowBytes);
void KPEnginePageFree(KPEnginePage *page);
// Makes the real brush the current tool with this pad (copied) and settings; `random01` supplies the spatter's random
// numbers.
void KPEnginePageSetRealBrush(KPEnginePage *page, const uint8_t *pad, int padWidth, int padHeight,
                              const KPRealBrushSettings *settings, const uint8_t rgb[3], double (*random01)(void));
// Makes the blur or smear brush the current tool with this pad (not copied: it must outlive the stroke).
void KPEnginePageSetPadBrush(KPEnginePage *page, RPadBrushKind kind, const uint8_t *pad, int padWidth, int padHeight);
// Makes a per-pixel effect brush (KPEffect) the current tool; its radius is in pixels.
void KPEnginePageSetPixelFx(KPEnginePage *page, KPEffect effect, int alternate, int radius);
// Makes an emboss or edge brush (a KPNeighborEffect) the current tool.
void KPEnginePageSetNeighborFx(KPEnginePage *page, KPNeighborEffect effect, int radius);
// Makes a whole-picture effect tool (see RWarpTool.h) the current tool.
void KPEnginePageSetWarp(KPEnginePage *page, RWarpKind kind, KPWarp warp, int strength, int alternate,
                         double (*random01)(void));
// Makes the drag-box tool the current tool: `commit` runs at the release (see RDragTool.h).
void KPEnginePageSetDrag(KPEnginePage *page, void (*commit)(RDragTool *tool, void *context), void *context);
// Makes the path tool the current tool: `commit` runs at the release (see RPathTool.h).
void KPEnginePageSetPath(KPEnginePage *page, void (*commit)(RPathTool *tool, void *context), void *context);
// Sets the path tool's per-vertex `step` (call it after KPEnginePageSetPath, before the press).
void KPEnginePageSetPathStep(KPEnginePage *page, void (*step)(RPathTool *tool, void *context));
// Makes a timer tool the current tool (see RTimerTool.h), and delivers the page's timer ticks to it.
void KPEnginePageSetTimer(KPEnginePage *page, void (*start)(void *, int, int), void (*tick)(void *),
                          void (*stop)(void *), void *context);
// Lets the current timer tool's ticks go on after the release while `lingers` says yes.
void KPEnginePageSetLingers(KPEnginePage *page, bool (*lingers)(void *context));
void KPEnginePageIdle(KPEnginePage *page);
// The mouse: a press starts a stroke (the pad is restored first, as the engine reloads it per stroke), drags extend it,
// a release ends it. The real brush tool of the page, for a host that wants to hook its per-stamp state (see
// RRealBrushTool.h).
static inline RRealBrushTool *KPEnginePageBrush(KPEnginePage *page)
{
    return &page->brush;
}
void KPEnginePageMouseDown(KPEnginePage *page, int x, int y);
void KPEnginePageMouseDragged(KPEnginePage *page, int x, int y);
void KPEnginePageMouseUp(KPEnginePage *page, int x, int y);
#endif

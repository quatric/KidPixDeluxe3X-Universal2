// The per-pixel effect brushes (Rembrandt::RPixelFXBrush and its subclasses: greyscale, sepia, solarize, ...) as a
// subclass of RToolBase. The original's driver (FUN_0001a944 and friends) runs the effect's pixel function over the
// tool's rectangle at every segment; this tool does so over the round pen area and applies it to a pixel once per
// stroke (the shell's rule, which keeps effects that are not idempotent from piling up as the brush moves over the same
// pixels). The effect is one of `KPEffect`.
#ifndef RPIXELFXTOOL_H
#define RPIXELFXTOOL_H
#include "RToolBase.h"
#include "RToolMgr.h"
#include "../Effects/KPColorEffects.h"

typedef struct {
    RToolBase base; // first
    KPEffect effect;
    int alternate;   // the effect's alternate mode (Option held)
    int radius;      // the pen radius in pixels
    uint8_t *pixels; // premultiplied RGBA, row 0 on top
    int width, height;
    size_t rowBytes;
    uint8_t *touched; // width * height, owned: pixels this stroke has already changed
    int neighbor; // -1, or a KPNeighborEffect: emboss and edge read the pixel two right and two below from the picture
                  // as the stroke began
    uint8_t *snapshot; // that picture, owned, taken at the press when neighbor >= 0
    int x, y;
    RTool rtool;
} RPixelFxTool;

void RPixelFxToolInit(RPixelFxTool *tool, KPEffect effect, int alternate, int radius, uint8_t *pixels, int width,
                      int height, size_t rowBytes);
// Makes the tool an emboss or edge brush (a KPNeighborEffect) instead of a plain per-pixel effect.
void RPixelFxToolSetNeighbor(RPixelFxTool *tool, KPNeighborEffect effect);
void RPixelFxToolFree(RPixelFxTool *tool);
#endif

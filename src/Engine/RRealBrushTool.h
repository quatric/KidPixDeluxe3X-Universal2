// A concrete tool on the reconstructed engine path: the real brush (Rembrandt::RRealBrush) as a subclass of RToolBase.
// The base class gives it the stroke start (slot 8), the Bresenham walk (slot 20, RToolBaseStrokeLine) and the point
// filter (slot 12); this file overrides what a stroking brush overrides: slot 9 walks from the last point to the new
// one and slot 19 (the segment hook) lays one pad down at the position the segments have reached, through the ported
// stamp (`KPRealBrushStamp`, FUN_001297a8). RToolMgr drives it through the adapter below. Which slot starts the first
// pad is not known; the pad is laid at the press, from the stroke start hook (slot 35).
#ifndef RREALBRUSHTOOL_H
#define RREALBRUSHTOOL_H
#include "RToolBase.h"
#include "RToolMgr.h"
#include "../Effects/KPRealBrush.h"

typedef struct RRealBrushTool {
    RToolBase base;               // first, so an RToolBase pointer is the tool's
    KPRealBrushSettings settings; // the tool's section of KPD3.cfg
    uint8_t *pad; // the pad (padWidth x padHeight coverage bytes); the stamp wears it down when dryOutRate is set
    int padWidth, padHeight;
    uint8_t rgb[3];
    uint8_t *pixels; // the picture painted on: 4 bytes per pixel, row 0 on top
    int width, height;
    size_t rowBytes;
    double (*random01)(void);
    unsigned dryCounter;
    // what the host can change for every stamp (the original's brush reads these from its own state: the texture map
    // (+0x14c), the oscillation and the voice level that sizes the pad): `beforeStamp` runs first and may swap the pad
    // and set the offset and texture
    void (*beforeStamp)(struct RRealBrushTool *tool, void *context);
    void *context;
    int offsetX, offsetY;   // added to the pad's place for this stamp (reset to 0 before the hook runs)
    const uint8_t *texture; // an 8-bit texture map for the blend (KPRealBrushSetTexture) or NULL
    int textureWidth, textureHeight, textureInvert;
    int x, y;    // where the segments have taken the brush (the pad's centre)
    RTool rtool; // what RToolMgr calls
} RRealBrushTool;

// Sets the tool up on a picture and a pad (the pad is not copied) and fills `tool->rtool` for the manager; spacing is
// the stroke walk's.
void RRealBrushToolInit(RRealBrushTool *tool, uint8_t *pixels, int width, int height, size_t rowBytes, uint8_t *pad,
                        int padWidth, int padHeight, const KPRealBrushSettings *settings, const uint8_t rgb[3],
                        double (*random01)(void));

#endif

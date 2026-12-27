// The whole-picture effect tools (Rembrandt::RPinch, RSpherize, RRipple, RWhirl, RPulse, RKaleidoscope, RWavelet,
// RBurlap, RBubbles, RFlip, RShear: slot 53 of each is the warp driver, here `KPWarpImage`, `KPFlipImage`,
// `KPShearImage`) as one subclass of RToolBase. A press applies the effect to the whole picture around the point, and
// the tool has nothing to do while the stroke goes on.
#ifndef RWARPTOOL_H
#define RWARPTOOL_H
#include "RToolBase.h"
#include "RToolMgr.h"
#include "../Effects/KPWarpEffects.h"

typedef enum { RWarpGeometric, RWarpFlip, RWarpShear } RWarpKind;

typedef struct {
    RToolBase base; // first
    RWarpKind kind;
    KPWarp warp;     // RWarpGeometric: which mapping
    int strength;    // the warp's strength, or the shear's
    int alternate;   // flip: top to bottom; shear and warps: the second mode
    uint8_t *pixels; // 4 bytes per pixel, row 0 on top
    int width, height;
    size_t rowBytes;
    double (*random01)(void);
    RTool rtool;
} RWarpTool;

void RWarpToolInit(RWarpTool *tool, RWarpKind kind, KPWarp warp, int strength, int alternate, uint8_t *pixels,
                   int width, int height, size_t rowBytes, double (*random01)(void));
#endif

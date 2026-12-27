// The blur and smear brushes (Rembrandt::RBlurBrush and RSmearBrush, slot 19 of each) as subclasses of RToolBase, like
// RRealBrushTool: slot 9 walks the stroke, slot 19 (the segment hook) does the brush's work through the ported steps
// (`KPBlurBrushStamp`, `KPSmearBrushStep`). Extrusion (RExtrusionBrush, KPExtrusionBrushStamp) stamps its pad like
// blur, with the glint pad and the colour. Blur stamps its pad at every position the walk reaches (also at the press);
// smear carries a square of paint along, picking it up and laying it down on each segment, and starts from the square
// at the press.
#ifndef RPADBRUSHTOOL_H
#define RPADBRUSHTOOL_H
#include "RToolBase.h"
#include "RToolMgr.h"

typedef enum { RPadBrushBlur, RPadBrushSmear, RPadBrushExtrusion } RPadBrushKind;

typedef struct {
    RToolBase base; // first
    RPadBrushKind kind;
    uint8_t *pixels; // 4 bytes per pixel, row 0 on top
    int width, height;
    size_t rowBytes;
    const uint8_t *pad; // the pad, not owned
    int padWidth, padHeight;
    int x, y;             // blur: the pad's centre as the walk reached it
    uint8_t *carry;       // smear: the carried square (pen x pen x 4), owned
    int pen, left, top;   // smear: the square's size and its top left corner
    const uint8_t *glint; // extrusion: the second pad, with its size, the glint's offset (1, or 2 above the smallest
                          // size) and the colour
    int glintWidth, glintHeight, glintOffset;
    uint8_t rgb[3];
    RTool rtool;
} RPadBrushTool;

void RPadBrushToolInit(RPadBrushTool *tool, RPadBrushKind kind, uint8_t *pixels, int width, int height, size_t rowBytes,
                       const uint8_t *pad, int padWidth, int padHeight);
// For the extrusion brush: the glint pad and the paint colour (call after RPadBrushToolInit).
void RPadBrushToolSetExtrusion(RPadBrushTool *tool, const uint8_t *glint, int glintWidth, int glintHeight,
                               int glintOffset, const uint8_t rgb[3]);
void RPadBrushToolFree(RPadBrushTool *tool);
#endif

// The rectangle-drag tools (lines, squares, circles and their outlines, fills over a box, gradient, pattern, rainbow,
// doors, windows, roofs, curves and the cut boxes: the engine's shape tools and RFill family) as one subclass of
// RToolBase: the press records the start, drags keep the current point (the rubber band), and the release hands the box
// between the two to `commit`, which is where a concrete tool paints. What each tool paints stays with the host's paint
// code (the engine's own code for them is a page and region layer that is not reconstructed); the tool manager, the
// base tool's stroke start and the press / drag / release order are the engine's.
#ifndef RDRAGTOOL_H
#define RDRAGTOOL_H
#include "RToolBase.h"
#include "RToolMgr.h"

typedef struct RDragTool {
    RToolBase base; // first
    int startX, startY, currentX, currentY;
    void (*commit)(struct RDragTool *tool, void *context); // called at the release with start and current set
    void *context;
    RTool rtool;
} RDragTool;

void RDragToolInit(RDragTool *tool, void (*commit)(RDragTool *tool, void *context), void *context);
#endif

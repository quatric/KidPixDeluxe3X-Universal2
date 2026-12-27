#ifndef RFILLGEOM_H
#define RFILLGEOM_H
#include <stdint.h>

/* Shared pure helpers of the RFill family (RFill 0x353268, RSolidFill 0x354b08, RPatternFill,
   RGradientFill). */
typedef struct {
    int16_t left, top, right, bottom;
} RFillRect;

/* Serialised size returned by slots 0x14 and 0x18 (FUN_0012eb1a / FUN_0012eaca). */
enum { RFillRecordSize = 0x378 };

/* FUN_0012ece8: the template rect (globals 0x37a6c0..c7) is moved so its centre sits on the
   packed point (v << 16 | h); halves use C integer division like the original. */
RFillRect RFillCentre(RFillRect templateRect, uint32_t packedPoint);

/* FUN_00135f1e: splits a packed point into the two shorts stored at +0x114 and +0x116. */
void RFillSplitPoint(uint32_t packed, int16_t *h, int16_t *v);

/* RGradientFill (0x353968) FUN_0013198a: a gradient holds up to 8 stops of 6 bytes (a 32-bit
   colour part and a 16-bit part). Copies them into the render record and stores count-1 at +0x1c.
   Returns the number copied, 0 when the source has 9 or more stops (the original skips). */
typedef struct {
    uint32_t a;
    uint16_t b;
} RGradientStop;
int RGradientCopyStops(const RGradientStop *src, unsigned count, RGradientStop *dst, int16_t *lastIndex);

/* FUN_001318b6: the two rects at +0x110/+0x114 are the rect pair at +0x6c/+0x70 moved so the
   first rect's top-left becomes the origin. */
void RFillOriginShift(RFillRect *a, RFillRect *b);

/* RParticle (0x354308) FUN_00130c6a: moves the rect by (point - previous position). */
void RRectMoveBy(RFillRect *r, uint32_t packedPoint, int16_t prevH, int16_t prevV);
/* RParticle FUN_00134ed6: default three shorts (slot 0). */
void RParticleDefaults(int16_t out[3]);
/* RParticle FUN_00135c58: position as floats, from the packed point. */
void RParticleSetPosition(uint32_t packed, float *x, float *y, int16_t *h, int16_t *v);

/* Tool cursor crosshair, FUN_0013c714 (RSpiral and the other 48-slot tool classes): two thin
   stroked rects (line width 0.5, black). The vertical bar is {w/2, 0, 0.5, w}, the horizontal bar
   {0, h/2, h, 0.5}, where w and h are the (right-left) and (bottom-top) of the tool's rect. */
typedef struct {
    float x, y, w, h;
} RCrossRect;
void RCrosshairRects(int16_t left, int16_t top, int16_t right, int16_t bottom, RCrossRect *vertical,
                     RCrossRect *horizontal);

/* Ring cursor of the tool base, FUN_0013c56e: a white ring (radius r - 0.7) inside a black ring
   (radius r), centre (w/2+1, h/2+1), r = w/2; nothing is drawn when r < 3. Returns 0 then. */
typedef struct {
    float cx, cy, outerR, innerR;
} RRingCursor;
int RRingCursorGeom(int16_t left, int16_t top, int16_t right, int16_t bottom, RRingCursor *out);
/* FUN_0013cfd8: centre of a tool rect, truncating like the original. */
void RToolCentre(int16_t left, int16_t top, int16_t right, int16_t bottom, int16_t *h, int16_t *v);
/* FUN_0013aefe: repeat gate; fires when the deadline passed and then moves it by one period. */
int RRepeatGate(uint32_t now, uint32_t *deadline, uint32_t period);
/* RTree slot 0x44 (FUN_0013faf6) record size. */
enum { RTreeRecordSize = 0xdd8 };

/* Mouse-move filter shared by about 40 tool classes, FUN_0012a508. With smoothing off a repeat of
   the last point means "dot" (virtual slot 0x4c) and any other point draws a segment (slot 0x50);
   with smoothing on, repeats and moves smaller than the threshold on both axes are dropped.
   On RMoveSegment the caller draws from *last to the new point; *last is updated here. */
typedef enum { RMoveIgnore = 0, RMoveDot = 1, RMoveSegment = 2 } RMoveAction;
RMoveAction RMoveFilter(int smoothing, uint16_t threshold, uint32_t *last, uint32_t point);

/* FUN_00128fd6 (11 + classes): splits two packed points into the four shorts at +0x138..+0x13e
   and returns the record size 0x378 (RFillRecordSize). */
void RStoreCorners(uint32_t a, uint32_t b, int16_t out[4]);

/* FUN_0013c49a (137 tool classes): the window rect of a tool's floating preview. `tool` is the
   tool rect (+0x64..+0x6a), `view` the canvas rect (+0xa0..+0xa6) and `screen` the global screen
   rect (FUN_0014e252). Half extents of the tool are subtracted so the preview centres on it. */
RFillRect RToolPreviewRect(RFillRect tool, RFillRect view, RFillRect screen);
/* FUN_0013b35a: forwards to the rect setter only when the tool's flag byte (+0x70) is set. */
int RToolFlagSet(uint8_t flagByte);

/* FUN_00100a96: the source cell of a 4 x 6 picture grid and its letterboxed fit to the screen
   shape. `index` 1..24 counts left to right then down (anything else, including 0, gives the
   top-left cell with a quarter width and sixth height as the original does); `frame` is the whole
   picture rect and `screen` the screen rect. Returns the cell rect after the aspect adjustment. */
RFillRect RGridCellFit(RFillRect frame, uint16_t index, RFillRect screen);
#endif

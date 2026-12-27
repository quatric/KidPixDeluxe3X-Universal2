#ifndef RLEAF150_H
#define RLEAF150_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf130.h"

/* Hundred-and-fiftieth batch: the Bezier outline stroke (the curve twin of RStrokePolylines). */

typedef void (*RCurveTo150)(uint32_t ctx, float x1, float y1, float x2, float y2, float x3, float y3);

/* FUN_0016ad38: with white strokes and fills of width 1: each path (twelve-byte entries from word p + 0x2c, ending word
 * p + 0x30; word 0 = elements, word 1 = end, 24 bytes each: point floats +0 / +4, in-control +8 / +12, out-control
 * +0x10 / +0x14) is moved to its first point and curved to each following element (out-control of the previous,
 * in-control and point of the next), every coordinate mapped (x - dx, dy - y); drawPath() at the end. */
void RStrokeCurves(const RGuest70 *g, uint32_t p, uint32_t ctx, int16_t dx, int16_t dy, const RCgOps130 *cg,
                   RCurveTo150 curveTo);
#endif

// The engine's curve flattening (the Curve tool's path, FUN_001337c4 and FUN_0013358e): a cubic through four points
// given as control values is split in halves until both end tangents are shorter than the tolerance, then each piece is
// reported as a line segment in 16 bit coordinates.
#ifndef RCURVE_H
#define RCURVE_H

typedef void (*RCurveSegment)(void *context, short x0, short y0, short x1, short y1);

// FUN_0013358e: one piece, from (x0, y0) to (x1, y1) with end tangents (t0x, t0y) and (t1x, t1y) (the engine's
// quarter-scaled form). Reports the pieces in order through `segment`, whose coordinates are truncated to 16 bit.
// `tolerance` is the largest tangent component a piece may keep.
void RCurveFlatten(float x0, float y0, float x1, float y1, float t0x, float t0y, float t1x, float t1y, float tolerance,
                   RCurveSegment segment, void *context);

// FUN_001337c4: the Curve tool's starting form. `p` holds nine floats: the points (0, 1), (2, 3), (4, 5) and (6, 7) and
// the tolerance (8); the first two are the ends, the others control points. The tangents it hands to the flattener are
// -1/4 of the second difference forms read from the binary.
void RCurveFromPoints(const float p[9], RCurveSegment segment, void *context);
#endif

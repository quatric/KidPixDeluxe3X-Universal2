#include "RCurve.h"
#include <math.h>

void RCurveFlatten(float x0, float y0, float x1, float y1, float t0x, float t0y, float t1x, float t1y, float tol,
                   RCurveSegment segment, void *context)
{
    if (tol <= fabsf(t0x) || tol <= fabsf(t1x) || tol <= fabsf(t0y) || tol <= fabsf(t1y)) {
        float hx = (t1x + t0x) * 0.5f, hy = (t1y + t0y) * 0.5f;
        float mx = (x1 + x0) * 0.5f + hx, my = (y1 + y0) * 0.5f + hy;
        hx *= 0.25f;
        hy *= 0.25f;
        RCurveFlatten(x0, y0, mx, my, t0x * 0.25f, t0y * 0.25f, hx, hy, tol, segment, context);
        RCurveFlatten(mx, my, x1, y1, hx, hy, t1x * 0.25f, t1y * 0.25f, tol, segment, context);
    } else
        segment(context, (short)(int)x0, (short)(int)y0, (short)(int)x1, (short)(int)y1);
}

void RCurveFromPoints(const float *p, RCurveSegment segment, void *context)
{
    float ax = p[0] * 3.0f + p[4] * -6.0f + p[6] * 3.0f;
    float ay = p[1] * 3.0f + p[5] * -6.0f + p[7] * 3.0f;
    RCurveFlatten(p[0], p[1], p[2], p[3], ax * -0.25f, ay * -0.25f,
                  (ax + ((p[4] * 3.0f - p[0]) + p[6] * -3.0f + p[2]) * 3.0f) * -0.25f,
                  (ay + ((p[5] * 3.0f - p[1]) + p[7] * -3.0f + p[3]) * 3.0f) * -0.25f, p[8], segment, context);
}

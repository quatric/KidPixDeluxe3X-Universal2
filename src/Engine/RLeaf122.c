#include "RLeaf122.h"

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static uint16_t ld(const RGuest70 *g, uint32_t a)
{
    return (uint16_t)g->rd16(a);
}

static void scale1(const RGuest70 *g, uint32_t at, float s)
{
    g->wr8(at, (uint8_t)(int8_t)(int)((float)(int)(int8_t)rb(g, at) * s));
}

void RScaleBytes(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RFloat2_117 scale)
{
    uint32_t n = g->rd32(p);
    float s = scale(a, b);
    for (uint32_t r = p + 4; r != p + 4 + n * 12; r += 12) {
        uint32_t stride = g->rd32(r), len = g->rd32(r + 4), data = g->rd32(r + 8);
        if (len == 0 || data == 0) continue;
        for (uint32_t lane = 0; lane < stride; lane++) {
            for (uint32_t at = data + lane; at != len + data + lane; at += stride) {
                scale1(g, at, s);
                at += stride;
                scale1(g, at, s);
                at += stride;
                scale1(g, at, s);
                at += stride;
                scale1(g, at, s);
            }
        }
    }
}

uint32_t RPutRecordsC(const RGuest70 *g, uint32_t p, uint32_t rec, int32_t n, uint32_t scratch, RCall8 put, RCall8 put8,
                      RCall8 put1ce)
{
    if (rec == 0) return put8(p, 8, 0, 0, 0, 0, 0, 0);
    uint32_t units;
    if (ld(g, rec) < 0xff) {
        g->wr16(scratch, (int16_t)((ld(g, scratch) & 0xff00) | (ld(g, rec) & 0xff)));
        units = 1;
    } else {
        g->wr16(scratch, (int16_t)((ld(g, scratch) & 0xff00) | 0xff));
        if (put(p, 1, scratch, 0, 0, 0, 0, 0) != 0) return g->rd32(p + 4);
        g->wr16(scratch, g->rd16(rec));
        units = 2;
    }
    if (put(p, units, scratch, 0, 0, 0, 0, 0) == 0) {
        uint16_t i = 0;
        uint32_t err;
        do {
            if (ld(g, rec) <= i) break;
            g->wr16(scratch, g->rd16(rec + (uint32_t)i * 6 + 2));
            if (put(p, 2, scratch, 0, 0, 0, 0, 0) != 0) break;
            err = put1ce(p, rec + (uint32_t)i * 6 + 4, 2 < n, 0, 0, 0, 0, 0);
            i++;
        } while (err == 0);
    }
    return g->rd32(p + 4);
}

static void mult(double a, double b, double c, double d, double e, double f, RMultMatrix122 m)
{
    double mat[16] = {a, b, 0, 0, c, d, 0, 0, 0, 0, 1.0, 0, e, f, 0, 1.0};
    m(mat);
}

void RMultAffine(float a, float b, float c, float d, float e, float f, RMultMatrix122 m)
{
    mult(a, b, c, d, e, f, m);
}

void RMultAffineFixed(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, RMultMatrix122 m)
{
    mult(a * 1.52587890625e-05, b * 1.52587890625e-05, c * 1.52587890625e-05, d * 1.52587890625e-05, (double)e,
         (double)f, m);
}

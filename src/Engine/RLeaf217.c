#include "RLeaf217.h"
#include <math.h>
#include <string.h>

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

uint32_t RParseKeySpec(const RGuest70 *g, uint32_t buf, int16_t len, uint32_t idxOut, uint32_t flagsAddr,
                       RCall8 parseKey)
{
    uint32_t flags = 0;
    g->wr16(idxOut, 0);
    for (;;) {
        int16_t i = (int16_t)g->rd16(idxOut);
        if ((int32_t)len <= (int32_t)i) return flags;
        uint8_t c = rb(g, buf + (uint32_t)(int32_t)i);
        if (c == '+')
            flags |= 0x400;
        else if (c == '!')
            flags |= 0x200;
        else if (c == '?')
            flags |= 0x800;
        else if (c == '^')
            flags |= 0x100;
        else {
            uint32_t at = buf + (uint32_t)(int32_t)i;
            if (rb(g, at) == 'k' && rb(g, at + 1) == 'e' && rb(g, at + 2) == 'y') {
                g->wr32(flagsAddr, flags);
                int16_t used = (int16_t)parseKey(at, (uint32_t)(int32_t)(int16_t)(len - i), flagsAddr, 0, 0, 0, 0, 0);
                flags = g->rd32(flagsAddr);
                g->wr16(idxOut, (int16_t)(used + i));
            } else {
                flags = (flags & 0xffffff00u) | c;
            }
        }
        g->wr16(idxOut, (int16_t)(g->rd16(idxOut) + 1));
    }
}

static float F(const RGuest70 *g, uint32_t a)
{
    uint32_t v = g->rd32(a);
    float f;
    memcpy(&f, &v, 4);
    return f;
}
static void S(const RGuest70 *g, uint32_t a, float f)
{
    uint32_t v;
    memcpy(&v, &f, 4);
    g->wr32(a, v);
}

static void scaleM(const RGuest70 *g, uint32_t m, float sx, float sy)
{
    S(g, m, F(g, m) * sx);
    S(g, m + 4, F(g, m + 4) * sx);
    S(g, m + 8, F(g, m + 8) * sy);
    S(g, m + 12, F(g, m + 12) * sy);
}

static void translateM(const RGuest70 *g, uint32_t m, float x, float y)
{
    float a = F(g, m), b = F(g, m + 4), c = F(g, m + 8), d = F(g, m + 12), tx = F(g, m + 16), ty = F(g, m + 20);
    S(g, m + 16, a * x + c * y + tx);
    S(g, m + 20, b * x + d * y + ty);
}

void RBuildFitTransform(const RGuest70 *g, uint32_t self, uint32_t rect, uint32_t refRect, uint32_t identityAddr,
                        uint8_t flip)
{
    uint32_t m = g->rd32(self + 4);
    for (uint32_t i = 0; i < 24; i += 4)
        g->wr32(m + i, g->rd32(identityAddr + i));
    float rh = fabsf(F(g, refRect + 12)), h = fabsf(F(g, rect + 12));
    float rw = fabsf(F(g, refRect + 8)), w = fabsf(F(g, rect + 8));
    scaleM(g, m, rw / w, rh / h);
    float midY = F(g, rect + 4) + F(g, rect + 12) / 2.0f, midX = F(g, rect) + F(g, rect + 8) / 2.0f;
    translateM(g, m, -midX, -midY);
    if (flip != 0) {
        scaleM(g, m, 1.0f, -1.0f);
        translateM(g, m, 0.0f, -h);
    }
}

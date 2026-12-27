#include "RLeaf213.h"
#include <string.h>

static float F(uint32_t v)
{
    float f;
    memcpy(&f, &v, 4);
    return f;
}
static uint32_t B(float f)
{
    uint32_t v;
    memcpy(&v, &f, 4);
    return v;
}

void RApplyGains(const RGuest70 *g, uint32_t self, uint32_t bufs, uint32_t count, uint32_t offset, uint32_t useAlt,
                 void (*fail)(int32_t code))
{
    uint32_t nch = g->rd32(bufs);
    if (nch == 0) {
        fail((int32_t)0xffffd58c);
        return;
    }
    int32_t avail = (int32_t)(g->rd32(self + 0x44) - offset);
    if (avail < 0) {
        fail(-1);
        return;
    }
    uint32_t table = useAlt == 0 ? g->rd32(self + 0x28) : g->rd32(self + 0x34);
    uint32_t pg = table + offset * 4;
    uint32_t n = count <= (uint32_t)avail ? count : (uint32_t)avail;
    if (nch == 1) {
        uint32_t p = g->rd32(bufs + 12);
        if (p != 0) {
            uint32_t end = p + n * g->rd32(bufs + 4) * 4;
            for (; p != end; p += 4) {
                g->wr32(p, B(F(g->rd32(p)) * F(g->rd32(pg))));
                pg += 4;
            }
        }
    } else {
        for (uint32_t k = 0; k < nch; k++) {
            uint32_t p = g->rd32(bufs + 4 + k * 12 + 8);
            if (p == 0) continue;
            uint32_t q = pg;
            for (uint32_t i = 0; i < n; i++, p += 4, q += 4)
                g->wr32(p, B(F(g->rd32(p)) * F(g->rd32(q))));
        }
    }
}

void RTransformRegion(const RGuest70 *g, uint32_t self, uint32_t h, uint32_t scratchIn, uint32_t scratchOut,
                      RCall8 isRegion, RCall8 master, RCall8 lock, RCall8 size, RCall8 xform, RCall8 unionRect,
                      RCall8 unlock, void (*failBadRegion)(void))
{
    if ((int16_t)isRegion(h, 0, 0, 0, 0, 0, 0, 0) != 0 && h != 0) {
        uint32_t m = master(h, 0, 0, 0, 0, 0, 0, 0);
        if (m != 0 && (int16_t)g->rd16(m + 0xe) != 0) {
            uint32_t base = lock(h, 0, 0, 0, 0, 0, 0, 0);
            for (uint32_t left = size(h, 0, 0, 0, 0, 0, 0, 0); left != 0;) {
                for (uint32_t i = 0; i < 2; i++)
                    g->wr32(scratchIn + i * 4, g->rd32(base + 0x10 + i * 4));
                g->wr32(scratchOut, 0);
                g->wr32(scratchOut + 4, 0);
                xform(self, scratchIn, scratchOut, 0, 0, 0, 0, 0);
                g->wr32(base + 0x10, g->rd32(scratchOut));
                g->wr32(base + 0x14, g->rd32(scratchOut + 4));
                g->wr32(base + 4, g->rd32(scratchOut));
                g->wr32(base + 8, g->rd32(scratchOut + 4));
                for (uint32_t k = 1; k < (uint16_t)g->rd16(base + 0xe); k++) {
                    uint32_t r = base + 0x10 + k * 8;
                    g->wr32(scratchIn, g->rd32(r));
                    g->wr32(scratchIn + 4, g->rd32(r + 4));
                    g->wr32(scratchOut, 0);
                    g->wr32(scratchOut + 4, 0);
                    xform(self, scratchIn, scratchOut, 0, 0, 0, 0, 0);
                    g->wr32(r, g->rd32(scratchOut));
                    g->wr32(r + 4, g->rd32(scratchOut + 4));
                    unionRect(base + 4, r, 0, 0, 0, 0, 0, 0);
                }
                uint32_t step = (uint32_t)(uint16_t)g->rd16(base + 0xe) * 8 + 0x10;
                base += step;
                left -= step;
            }
            unlock(h, 0, 0, 0, 0, 0, 0, 0);
            return;
        }
    }
    failBadRegion();
}

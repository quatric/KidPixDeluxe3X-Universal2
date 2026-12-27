#include "RLeaf155.h"

static uint32_t toUint(float f)
{
    if (f <= 0.0f) f = 0.0f;
    if (f >= 4294967296.0f) return 0xffffffffu;
    if (f >= 2147483648.0f) return (uint32_t)(int32_t)(f - 2147483648.0f) + 0x80000000u;
    return (uint32_t)(int32_t)f;
}

uint32_t RSetRoundedFloat(const RGuest70 *g, uint32_t p1, uint32_t kind, uint32_t p3, uint32_t p4, float f, uint32_t p6,
                          RGetIdx155 get, RFloatApply155 apply, RSetIdxFloat155 set)
{
    if (kind < 6) {
        uint32_t bit = 1u << (kind & 0x1f);
        int round = 1;
        if ((bit & 0x33) == 0) {
            if ((bit & 4) == 0) {
                round = 0;
            } else if (f != (float)get(p1, 2)) {
                g->wr32(p1 + 0x154, g->rd32(p1 + 0x154) | 2);
            }
        }
        if (round) {
            uint32_t u = toUint(f);
            f = (float)(u & 0xfff0) + (float)(u >> 16) * 65536.0f;
        }
    }
    uint32_t r = apply(p1, kind, p3, p4, f, p6);
    if (r == 0) {
        if (kind == 0) {
            if (f <= (float)get(p1, 2)) return 0;
        } else {
            if (kind != 1) return 0;
            if ((float)get(p1, 2) <= f) return 0;
        }
        set(p1, 2, f);
    }
    return r;
}

void RDefaultFontList(const RGuest70 *g, uint32_t p1, uint32_t out, uint32_t defTok, uint32_t nameB, uint32_t nameC,
                      uint32_t cmpTok, uint32_t cbs, uint32_t scratch, RCall8 prep, RCall8 getDefault,
                      RCallPair151 find, RCall8 build, RCall8 release, RCall8 array)
{
    if (out == 0) return;
    prep(p1, 0, 0, 0, 0, 0, 0, 0);
    uint32_t def = getDefault(defTok, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(scratch, def);
    g->wr32(scratch + 4, nameB);
    g->wr32(scratch + 8, nameC);
    g->wr32(scratch + 12, 0);
    for (uint32_t i = 0; i != 3; i++) {
        if (g->rd32(scratch + 4 * i) != 0) {
            uint64_t r = find(g->rd32(p1 + 0x48), g->rd32(p1 + 0x4c), scratch + 4 * i, cmpTok);
            uint32_t lo = (uint32_t)r, hi = (uint32_t)(r >> 32);
            if (lo != hi) {
                g->wr32(scratch + 12, build(p1, (uint32_t)(((int32_t)(lo - g->rd32(p1 + 0x48)) >> 3) * 0xaaaaaaabu), 0,
                                            0, 0, 0, 0, 0));
                break;
            }
        }
    }
    if (def != 0) release(def, 0, 0, 0, 0, 0, 0, 0);
    uint32_t arr = 0;
    if (g->rd32(scratch + 12) != 0) arr = array(0, scratch + 12, 1, cbs, 0, 0, 0, 0);
    g->wr32(out, arr);
}

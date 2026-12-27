#include "RLeaf211.h"
#include <string.h>

uint32_t RGetLayerProperty(const RGuest70 *g, uint32_t self, uint32_t id, uint32_t a, uint32_t b, uint32_t out,
                           uint32_t buf, double (*getScale)(uint32_t at),
                           void (*fillMatrix)(const RGuest70 *g, uint32_t buf, double d),
                           void (*fillRect)(const RGuest70 *g, uint32_t buf, uint32_t at), RCall8 base)
{
    if (id == 0xfa01) {
        fillMatrix(g, buf, getScale(self + 0xec));
        for (uint32_t i = 0; i < 16; i++)
            g->wr32(out + i * 4, g->rd32(buf + i * 4));
    } else if (id == 64000) {
        g->wr32(out, g->rd32(self + 0xf8));
    } else if (id == 0xfa02) {
        fillRect(g, buf, self + 0xec);
        for (uint32_t i = 0; i < 4; i++)
            g->wr32(out + i * 4, g->rd32(buf + i * 4));
    } else if (id == 0xfa03) {
        g->wr8(out, (uint8_t)g->rd32(self + 0x308));
    } else {
        return base(self, id, a, b, out, 0, 0, 0);
    }
    return 0;
}

static void putPair(const RGuest70 *g, uint32_t out, uint32_t w0, uint32_t w1, uint32_t w2)
{
    g->wr32(out, w0);
    g->wr32(out + 4, w1);
    g->wr32(out + 8, w2);
}

uint32_t RMotionPathStep(const RGuest70 *g, uint32_t out, uint32_t obj, uint32_t atEnd)
{
    g->wr32(out, 0);
    g->wr32(out + 4, 0x3f800000);
    g->wr32(out + 8, 0);
    uint32_t idx = g->rd32(obj + 0x10);
    uint32_t begin = g->rd32(obj + 4);
    uint32_t n = (g->rd32(obj + 8) - begin) / 12;
    if (idx >= n) return out;
    int16_t s30 = (int16_t)g->rd16(obj + 0x30), s32 = (int16_t)g->rd16(obj + 0x32);
    int16_t s34 = (int16_t)g->rd16(obj + 0x34), s36 = (int16_t)g->rd16(obj + 0x36);
    uint16_t flag;
    if (s30 == 0 || s32 != 0 || idx != 0 || ((int16_t)g->rd16(obj + 0x14) == 0 && (int16_t)g->rd16(obj + 0x16) == 0)) {
        putPair(g, out, g->rd32(begin + idx * 12), g->rd32(begin + idx * 12 + 4), g->rd32(begin + idx * 12 + 8));
        if (s34 != 0) {
            int16_t dx = (int16_t)(-(int16_t)g->rd16(out)), dy = (int16_t)(-(int16_t)g->rd16(out + 2));
            g->wr16(out, dx);
            g->wr16(out + 2, dy);
            float f;
            uint32_t w = g->rd32(out + 4);
            memcpy(&f, &w, 4);
            f = 1.0f / f;
            memcpy(&w, &f, 4);
            g->wr32(out + 4, w);
            g->wr32(out + 8, g->rd32(out + 8) ^ 0x80000000u);
        }
        g->wr16(obj + 0x14, (int16_t)((int16_t)g->rd16(obj + 0x14) - (int16_t)g->rd16(out)));
        g->wr16(obj + 0x16, (int16_t)((int16_t)g->rd16(obj + 0x16) - (int16_t)g->rd16(out + 2)));
        uint32_t cur = g->rd32(obj + 0x10);
        int last = cur == n - 1;
        int atEndFlag = (s34 != 0 && idx == 0) ? 1 : (s34 == 0 && last);
        flag = (uint16_t)atEndFlag;
        if (s32 == 0 || s36 != 0 || !atEndFlag) {
            if (s30 == 0 || s32 != 0 || !last)
                g->wr32(obj + 0x10, cur - 1 + (s34 == 0 ? 2u : 0u));
            else
                g->wr32(obj + 0x10, 0);
        } else {
            g->wr16(obj + 0x34, (int16_t)(s34 == 0));
        }
    } else {
        putPair(g, out, g->rd32(obj + 0x14), g->rd32(obj + 0x18), g->rd32(obj + 0x1c));
        g->wr32(obj + 0x14, 0);
        flag = 0;
    }
    if ((int16_t)g->rd16(obj + 0x36) != 0) g->wr16(obj + 0x36, 0);
    if (atEnd != 0) g->wr16(atEnd, (int16_t)flag);
    return out;
}

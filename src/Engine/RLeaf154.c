#include "RLeaf154.h"

static float bitsf(uint32_t u)
{
    union
    {
        uint32_t u;
        float f;
    } c;
    c.u = u;
    return c.f;
}
static uint32_t toUint(float f)
{
    if (f <= 0.0f) f = 0.0f;
    if (f >= 4294967296.0f) return 0xffffffffu;
    if (f >= 2147483648.0f) return (uint32_t)(int32_t)(f - 2147483648.0f) + 0x80000000u;
    return (uint32_t)(int32_t)f;
}

uint32_t RColorComponentsString(const RGuest70 *g, uint32_t self, uint32_t cls, uint32_t fmt, uint32_t scratch,
                                RMsg113 msg, RMsgFmt5_154 msgFmt, float (*roundf_)(float))
{
    msg(self, "getComponents:", scratch, 0);
    uint32_t a = toUint(roundf_(bitsf(g->rd32(scratch + 12)) * 100.0f));
    uint32_t b = toUint(roundf_(bitsf(g->rd32(scratch + 8)) * 255.0f));
    uint32_t c = toUint(roundf_(bitsf(g->rd32(scratch + 4)) * 255.0f));
    uint32_t d = toUint(roundf_(bitsf(g->rd32(scratch)) * 255.0f));
    return msgFmt(cls, "stringWithFormat:", fmt, d, c, b, a);
}

int32_t RRunPublishSheet(const RGuest70 *g, uint32_t self, uint32_t app, uint32_t emptyStr, uint32_t cls,
                         uint32_t scratch, RCall8 curDoc, RCall8 fallbackDoc, RCall8 fill, RMsg113 msg)
{
    uint32_t win = msg(self, "window", 0, 0);
    if (win == 0) return -0x3e9;
    uint32_t buf = 0, str = 0;
    uint32_t obj = curDoc(0, 0, 0, 0, 0, 0, 0, 0);
    if (obj == 0) {
        uint32_t o2 = fallbackDoc(0, 0, 0, 0, 0, 0, 0, 0);
        if (o2 != 0 && (int16_t)fill(o2, scratch, 0, 0, 0, 0, 0, 0) != 0) buf = scratch;
    } else {
        buf = g->rd32(obj + 8) + 0x8a;
    }
    if (buf != 0) str = msg(cls, "stringWithCString:encoding:", buf, 4);
    if (str == 0) str = emptyStr;
    msg(g->rd32(self + 60), "setStringValue:", str, 0);
    msg(g->rd32(self + 64), "setStringValue:", emptyStr, 0);
    msg(g->rd32(self + 68), "setStringValue:", emptyStr, 0);
    g->wr32(self + 152, (g->rd32(self + 152) & 0xfffffffb) | 2);
    return (int32_t)msg(app, "runModalForWindow:", win, 0);
}

uint32_t RSizedOpen(const RGuest70 *g, uint32_t p1, uint32_t p2, RCall8 make, RCall8 drop, uint32_t p5,
                    uint32_t scratch, RCall8 size, RCall8 funopen, RCall8 close, RCall8 release)
{
    uint32_t data = 0;
    if (p1 == 0) return 0;
    if (p2 != 0 && make != 0 && drop != 0) {
        if (g->rd32(p1) == 0x4d524f57) {
            uint32_t u2 = size(0, 0, 0, 0, 0, 0, 0, 0);
            if (u2 > 0x2d && (data = make(p5, u2, 0, 0, 0, 0, 0, 0)) != 0) {
                g->wr32(scratch, data);
                g->wr32(scratch + 4, data);
                g->wr32(scratch + 8, u2);
                uint32_t fp = funopen(scratch, 0, 0, 0, 0, 0, 0, 0);
                if (fp != 0) {
                    uint32_t u4 = size(0, 0, 0, 0, 0, 0, 0, 0);
                    close(fp, 0, 0, 0, 0, 0, 0, 0);
                    if (u2 == u4) {
                        g->wr32(p2, u2);
                        goto done;
                    }
                }
                drop(p5, data, u2, 0, 0, 0, 0, 0);
            }
        }
    }
    data = 0;
done:;
    uint32_t c = g->rd32(p1 + 4);
    g->wr32(p1 + 4, c - 1);
    if (c - 1 == 0) release(g->rd32(p1 + 12), p1, g->rd32(p1 + 8), 0, 0, 0, 0, 0);
    return data;
}

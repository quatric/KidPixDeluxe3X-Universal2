#include "RLeaf180.h"

int RXmlWriteString(const RGuest70 *g, uint32_t self, uint32_t str, RMsg113 msg, RCall8 strndupF, RCall8 write,
                    RCall8 freeF, RCall8 throwErr)
{
    uint32_t len = msg(str, "length", 0, 0);
    uint32_t cur = msg(str, "UTF8String", 0, 0);
    uint32_t name = strndupF(cur, len, 0, 0, 0, 0, 0, 0);
    if (name != 0) {
        int32_t n = (int32_t)write(g->rd32(self + 8), name, 0, 0, 0, 0, 0, 0);
        if (n != -1) {
            g->wr32(self + 12, g->rd32(self + 12) + (uint32_t)n);
            freeF(name, 0, 0, 0, 0, 0, 0, 0);
            return 1;
        }
        freeF(name, 0, 0, 0, 0, 0, 0, 0);
    }
    throwErr(msg(0, "exceptionFromLastError", 0, 0), 0, 0, 0, 0, 0, 0, 0);
    return 0;
}

static uint32_t bswap(uint32_t v)
{
    return v >> 24 | (v & 0xff0000) >> 8 | (v & 0xff00) << 8 | v << 24;
}

int32_t RWalkChunkTable(const RGuest70 *g, uint32_t p1, uint32_t chunk, uint32_t table, int32_t remaining, RCall8 call)
{
    while (7 < remaining) {
        for (uint32_t e = table; g->rd32(e) != 0; e += 8) {
            if (g->rd32(e + 4) == bswap(g->rd32(chunk + 4))) {
                int16_t r = (int16_t)call(g->rd32(e), p1, chunk, 0, 0, 0, 0, 0);
                if (r != 0) return r;
            }
        }
        uint32_t size = bswap(g->rd32(chunk));
        chunk += size;
        remaining -= (int32_t)size;
    }
    return 0;
}

void RPrintBackgroundColor(uint32_t p1, uint32_t out, const char *text, const uint32_t ch[4], RPuts178 puts,
                           RPutNum178 putNum, RCall8 dump, RCall8 endl)
{
    if (text != 0) puts(out, text);
    puts(out, "Set Background Color Action: ");
    dump(p1, out, 0, 0, 0, 0, 0, 0);
    puts(out, ", color = {");
    for (int i = 0; i < 4; i++) {
        if (i != 0) puts(out, ", ");
        putNum(out, ch[i]);
    }
    puts(out, "}");
    if (text != 0) endl(out, 0, 0, 0, 0, 0, 0, 0);
}

void RApplyThreeSlots(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 lookup, RCall8 apply)
{
    if (g->rd32(p + 0xfc) == 0) return;
    uint32_t r = lookup(g->rd32(p + 0xfc), 0, 0, 0, 0, 0, 0, 0);
    g->wr32(scratch, r);
    if (r == 0) return;
    for (uint32_t i = 0; i < 3; i++)
        apply(0, g->rd32(p + 0x130 + i * 4), scratch, 0, 0, 0, 0, 0);
}

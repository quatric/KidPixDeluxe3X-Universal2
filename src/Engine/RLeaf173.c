#include "RLeaf173.h"

static void rec(const RGuest70 *g, uint32_t dst, uint32_t src)
{
    for (uint32_t i = 0; i < 32; i += 4)
        g->wr32(dst + i, g->rd32(src + i));
}

uint32_t RDirectoryChunkLookup(const RGuest70 *g, uint32_t self, uint32_t typeCode, uint32_t identifier,
                               uint32_t scratch, RAssertFail127 assertFail, RMsg113 msg, RCall8 format, RCall8 exists)
{
    if (((g->rd32((self + 8) & ~3u) >> (((self + 8) & 3u) * 8)) & 0xff) == 0) assertFail(self, 0x77);
    uint32_t b0 = (uint32_t)(int32_t)(int8_t)typeCode;
    uint32_t b1 = (uint32_t)(int32_t)(int8_t)(typeCode >> 8);
    uint32_t b2 = (uint32_t)(int32_t)(int8_t)(typeCode >> 16);
    uint32_t b3 = (uint32_t)((int32_t)typeCode >> 24);
    uint32_t name = format(identifier, b3, b2, b1, b0, 0, 0, 0);
    if (name == 0) return 0;
    uint32_t url = msg(g->rd32(self + 4), "URLByAppendingPathComponent:isDirectory:", name, 0);
    g->wr8(scratch, 0);
    uint32_t path = msg(url, "path", 0, 0);
    uint32_t ok = exists(path, scratch, 0, 0, 0, 0, 0, 0);
    if ((uint8_t)ok == 0 || ((g->rd32(scratch & ~3u) >> ((scratch & 3u) * 8)) & 0xff) == 0) return 0;
    uint32_t obj = msg(0, "alloc", 0, 0);
    uint32_t abs = msg(url, "absoluteURL", 0, 0);
    obj = msg(obj, "initWithURL:isDirectory:", abs, 0);
    return msg(obj, "autorelease", 0, 0);
}

int RIterEqual(const RGuest70 *g, uint32_t pa, uint32_t pb)
{
    return g->rd32(pa) == g->rd32(pb);
}
int RIterNotEqual(const RGuest70 *g, uint32_t pa, uint32_t pb)
{
    return g->rd32(pa) != g->rd32(pb);
}

uint32_t RCopyBackward32(const RGuest70 *g, uint32_t first, uint32_t last, uint32_t destEnd)
{
    for (int32_t n = (int32_t)(last - first) >> 5; n > 0; n--) {
        last -= 32;
        destEnd -= 32;
        rec(g, destEnd, last);
    }
    return destEnd;
}

void RLinearInsert32(const RGuest70 *g, uint32_t pos, uint32_t value, RCall8 less)
{
    for (;;) {
        uint32_t prev = pos - 32;
        if (less(value, prev, 0, 0, 0, 0, 0, 0) == 0) break;
        rec(g, pos, prev);
        pos = prev;
    }
    rec(g, pos, value);
}

void RInsertionSort32(const RGuest70 *g, uint32_t first, uint32_t last, uint32_t scratch, RCall8 less)
{
    if (first == last) return;
    for (uint32_t i = first + 32; i != last; i += 32) {
        rec(g, scratch, i);
        if ((uint8_t)less(scratch, first, 0, 0, 0, 0, 0, 0) != 0) {
            RCopyBackward32(g, first, i, i + 32);
            rec(g, first, scratch);
        } else {
            RLinearInsert32(g, i, scratch, less);
        }
    }
}

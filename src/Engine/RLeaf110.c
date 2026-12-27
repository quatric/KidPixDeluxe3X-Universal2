#include "RLeaf110.h"
#include <stdio.h>
#include <string.h>

void RDisposeOwned(const RGuest70 *g, uint32_t p, RCall8 rel, RCall8 dispose)
{
    if (g->rd32(p + 8) != 0) rel(g->rd32(p + 8), 0, 0, 0, 0, 0, 0, 0);
    dispose(g->rd32(p) - 0xc, 0, 0, 0, 0, 0, 0, 0);
}

void RDisposeTwoStrings(const RGuest70 *g, uint32_t p, RCall8 delArr, RCall8 dispose)
{
    if (g->rd16(p + 0x14) != 0 && g->rd32(p + 0x20) != 0) delArr(g->rd32(p + 0x20), 0, 0, 0, 0, 0, 0, 0);
    dispose(g->rd32(p + 4) - 0xc, 0, 0, 0, 0, 0, 0, 0);
    dispose(g->rd32(p) - 0xc, 0, 0, 0, 0, 0, 0, 0);
}

void RDisposeStringTable(const RGuest70 *g, uint32_t gb, RCall8 dispose)
{
    for (uint32_t a = gb + 0x4c;; a -= 4) {
        dispose(g->rd32(a) - 0xc, 0, 0, 0, 0, 0, 0, 0);
        if (a == gb) break;
    }
}

void RDisposeElements(const RGuest70 *g, uint32_t p, RCall8 dispose, RCall8 tail)
{
    uint32_t end = g->rd32(p + 4);
    for (uint32_t e = g->rd32(p); e != end; e += 0x20)
        dispose(g->rd32(e) - 0xc, 0, 0, 0, 0, 0, 0, 0);
    tail(p, 0, 0, 0, 0, 0, 0, 0);
}

void RFreeRingAndString(const RGuest70 *g, uint32_t p, RCall8 del, RCall8 dispose)
{
    uint32_t n = g->rd32(p + 4);
    while (p + 4 != n) {
        uint32_t next = g->rd32(n);
        del(n, 0, 0, 0, 0, 0, 0, 0);
        n = next;
    }
    dispose(g->rd32(p) - 0xc, 0, 0, 0, 0, 0, 0, 0);
}

void RTagLine(const char *pad, const char *label, void (*emit)(const char *s), RTagBase110 base)
{
    base();
    if (pad != NULL) emit(pad);
    emit(label);
    if (pad != NULL) emit("\n");
}

int RFormatQuad(unsigned long a, unsigned long b, unsigned long c, unsigned long d, char *out, unsigned size)
{
    return snprintf(out, size, "{%lu, %lu, %lu, %lu}", a, b, c, d);
}

void RDeleteTextureName(const RGuest70 *g, uint32_t self, RCall8 delTex, RCall8 superDealloc)
{
    if (g->rd32(self + 4) != 0) delTex(1, self + 4, 0, 0, 0, 0, 0, 0);
    superDealloc(self, 0, 0, 0, 0, 0, 0, 0);
}

uint32_t RInitWithAnalizer(const RGuest70 *g, uint32_t self, uint32_t analizer, RCall8 superInit)
{
    uint32_t r = superInit(self, 0, 0, 0, 0, 0, 0, 0);
    if (r != 0) g->wr32(r + 4, analizer);
    return r;
}

int RTreeDistance(uint32_t a, uint32_t b, RCall64_110 range, uint32_t (*next)(uint32_t node))
{
    uint64_t r = range(a, b);
    uint32_t first = (uint32_t)r, last = (uint32_t)(r >> 32);
    int n = 0;
    while (last != first) {
        first = next(first);
        n++;
    }
    return n;
}

int RFindFontNameTerm(const RGuest70 *g, uint32_t a, int32_t cap, uint32_t buf, uint32_t name, uint32_t outp,
                      uint32_t scratch, int (*find)(uint32_t, uint32_t, int32_t, uint32_t, uint32_t, uint32_t))
{
    g->wr32(scratch, 0);
    g->wr32(scratch + 4, 0);
    int st = find(a, name, cap - 1, buf, scratch, scratch + 4);
    if (st == 0) {
        g->wr8(buf + g->rd32(scratch), 0);
        if (outp != 0) g->wr32(outp, g->rd32(scratch + 4));
    }
    return st;
}

void RRemoveObserverIfMatch(uint32_t a, uint32_t b, uint32_t key, int (*cmp)(uint32_t key),
                            void (*rem)(uint32_t, uint32_t))
{
    if (key == 0 || cmp(key) != 0) return;
    rem(a, b);
    rem(a, b);
}

void RRecordingDidFinish(const RGuest70 *g, uint32_t self, RCall8 onMain)
{
    uint32_t f = g->rd32(self + 184) | 2;
    g->wr32(self + 184, f);
    if ((f & 4) == 0) onMain(self, 0, 0, 0, 0, 0, 0, 0);
}

void RFinishRecordIfNeeded(const RGuest70 *g, uint32_t self, uint32_t output, RCall8 finish)
{
    if (g->rd32(self + 148) == output && (g->rd32(self + 184) & 4) == 0) finish(self, 0, 0, 0, 0, 0, 0, 0);
}

void RSetPlayerDelegate(const RGuest70 *g, uint32_t self, uint32_t d, uint32_t delegateOff, RCall8 alloc, RCall8 ctor,
                        uint32_t (*target)(uint32_t player))
{
    g->wr32(self + delegateOff, d);
    if (g->rd32(self + 8) != 0) return;
    uint32_t cb = alloc(8, 0, 0, 0, 0, 0, 0, 0);
    ctor(cb, self, 0, 0, 0, 0, 0, 0);
    g->wr32(self + 8, cb);
    g->wr32(target(g->rd32(self + 4)), cb);
}

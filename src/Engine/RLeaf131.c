#include "RLeaf131.h"

void RResizeObjects(const RGuest70 *g, uint32_t p, uint32_t n, uint32_t scratch, RCall8 size, RCall8 grow, RCall8 push,
                    RCall8 back, RIndirect3_131 make, RVcall75 vcall)
{
    uint32_t v = p + 8;
    uint32_t cur = size(v, 0, 0, 0, 0, 0, 0, 0);
    if (cur < n) {
        grow(v, n, 0, 0, 0, 0, 0, 0);
        while (size(v, 0, 0, 0, 0, 0, 0, 0) < n) {
            uint32_t fn = g->rd32(g->rd32(g->rd32(p)));
            uint32_t sz = size(v, 0, 0, 0, 0, 0, 0, 0);
            g->wr32(scratch, make(fn, g->rd32(p), g->rd32(p + 4), sz));
            push(v, scratch, 0, 0, 0, 0, 0, 0);
        }
    } else {
        while (n < size(v, 0, 0, 0, 0, 0, 0, 0)) {
            uint32_t obj = g->rd32(back(v, 0, 0, 0, 0, 0, 0, 0));
            g->wr32(p + 12, g->rd32(p + 12) - 4);
            if (obj != 0) vcall(obj, 4, 0, 0, 0, 0, 0);
        }
    }
}

void RInsertionSort(const RGuest70 *g, uint32_t first, uint32_t last, uint32_t scratch, RCall8 cmp, RCall8 shift)
{
    uint32_t a = scratch, b = scratch + 4;
    uint32_t cursor = first;
    if (first == last) return;
    for (;;) {
        uint32_t next = cursor + 4;
        if (last == next) break;
        uint32_t val = g->rd32(next);
        g->wr32(a, val);
        if ((cmp(a, first, 0, 0, 0, 0, 0, 0) & 0xff) == 0) {
            g->wr32(b, val);
            uint32_t at = next;
            for (;;) {
                uint32_t prev = at - 4;
                if ((cmp(b, prev, 0, 0, 0, 0, 0, 0) & 0xff) == 0) break;
                g->wr32(at, g->rd32(prev));
                at = prev;
            }
            g->wr32(at, g->rd32(b));
        } else {
            shift(first, next, cursor + 8, 0, 0, 0, 0, 0);
            g->wr32(first, g->rd32(a));
        }
        cursor = next;
    }
}

uint32_t RGetAudioBuffer(const RGuest70 *g, uint32_t p, uint32_t size, uint32_t scratch, RCall8 alloc, RCall8 lock,
                         RCall8 dataSize, RLog131 logf, RCall8 free1, RCall8 free2, RCall8 hookA, RCall8 hookB,
                         RCall8 push)
{
    uint32_t h = alloc(0x20, 0, 0, 0, 0, 0, 0, 0);
    if (h == 0) {
        logf("memAllocHandle FAILED for WAVEHDR in GetBuffer()");
        return 1;
    }
    uint32_t hdr = lock(h, 0, 0, 0, 0, 0, 0, 0);
    for (uint32_t i = 0; i < 8; i++)
        g->wr32(hdr + i * 4, 0);
    uint32_t dh = alloc(size, 0, 0, 0, 0, 0, 0, 0);
    if (dh == 0) {
        logf("memAllocHandle FAILED for data in GetBuffer()");
        free1(h, 0, 0, 0, 0, 0, 0, 0);
        free2(h, 0, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    g->wr32(hdr, lock(dh, 0, 0, 0, 0, 0, 0, 0));
    g->wr32(hdr + 4, dataSize(dh, 0, 0, 0, 0, 0, 0, 0));
    uint32_t data = g->rd32(hdr), len = g->rd32(hdr + 4);
    for (uint32_t i = 0; i < len; i++)
        g->wr8(data + i, 0);
    hookA(p, hdr, 0, 0, 0, 0, 0, 0);
    hookB(p, hdr, 0, 0, 0, 0, 0, 0);
    g->wr32(scratch, hdr);
    push(p + 0x28, scratch, 0, 0, 0, 0, 0, 0);
    return 0;
}

uint32_t RScanOtherChunks(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 fetchTb, RCall8 fetch, RVcall75 vcall)
{
    if (g->rd16(p + 0x88) == 0) return 0;
    if (g->rd16(p + 0x2a2) == 0) {
        uint32_t slot = scratch + 0x10, l20 = scratch + 8;
        g->wr32(slot, 0);
        fetchTb(p, 0x74424d50, 1, slot, 0, 0, 0, 0);
        uint32_t first = g->rd32(slot);
        if (first != 0 && (int16_t)vcall(first, 0x30, 0, 0, 0, 0, 0) == 0) {
            g->wr32(scratch, 0x003489c0);
            g->wr16(scratch + 4, 0);
            g->wr32(l20, 0);
            for (;;) {
                uint32_t c;
                do {
                    if ((int16_t)fetch(p, scratch, l20, 0x3f3f504f, 0, 0, 0, 0) == 0) return 0;
                    c = g->rd32(l20);
                    if (c == 0) return 0;
                } while (g->rd16(c + 0x34) != 0 || c == first);
                if ((int16_t)vcall(c, 0x30, 0, 0, 0, 0, 0) != 0) break;
            }
        }
    }
    return 1;
}

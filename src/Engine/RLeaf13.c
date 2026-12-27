#include "RLeaf13.h"
#include <string.h>

void RMapClear(RMapHeader *m, void (*erase)(RMapHeader *, void *))
{
    erase(m, m->root);
    m->leftmost = &m->header;
    m->root = NULL;
    m->rightmost = &m->header;
    m->count = 0;
}

uint8_t *RCopyRecords16(const uint8_t *first, const uint8_t *last, uint8_t *dst, void (*copy)(void *, const void *))
{
    for (long n = (last - first) >> 4; n > 0; n--) {
        copy(dst, first);
        first += 16;
        dst += 16;
    }
    return dst;
}

uint8_t *RCopyRecords16Backward(const uint8_t *first, const uint8_t *last, uint8_t *dstEnd,
                                void (*copy)(void *, const void *))
{
    for (long n = (last - first) >> 4; n > 0; n--) {
        last -= 16;
        dstEnd -= 16;
        copy(dstEnd, last);
    }
    return dstEnd;
}

int RCharClassOr4Wide(int c, int (*fallback)(void))
{
    if (c != 0x2c && c != 0x2e && c != 0x2f && c != 0x3a && c != 9) return fallback();
    return 4;
}

uint32_t RWord4OfFound(const uint8_t *f)
{
    uint32_t w = 0;
    if (f) memcpy(&w, f + 4, 4);
    return w;
}

uint32_t RSwapWord28(uint8_t *r, uint32_t v)
{
    uint32_t old;
    memcpy(&old, r + 0x28, 4);
    memcpy(r + 0x28, &v, 4);
    return old;
}

void RCopyIfSrc(void *dst, const void *src, void (*copy)(void *, const void *))
{
    if (src) copy(dst, src);
}

void RReplaceReleasing(uint8_t *o, void *nv, void (*release)(void *))
{
    void *old;
    memcpy(&old, o + 0x48, sizeof old);
    if (old == nv) return;
    if (old) release(old);
    memcpy(o + 0x48, &nv, sizeof nv);
}

void RCallIfNonNull(uint8_t *owner, uintptr_t v, void (*fn)(uint8_t *, uintptr_t *))
{
    if (v) fn(owner + 0x10, &v);
}

void RClearTwoThenInit(uint8_t *o, void (*init)(uint8_t *))
{
    uint32_t z = 0;
    memcpy(o + 0x124, &z, 4);
    memcpy(o + 0x148, &z, 4);
    init(o);
}

void RClearHeaderThenInit(uint32_t *w, void (*init)(uint32_t *))
{
    w[0] = w[1] = w[2] = 0;
    memset((uint8_t *)w + 0xc, 0, 4);
    init(w);
}

void RInitThenClear203da0(uint8_t *o, void (*init)(uint8_t *))
{
    init(o);
    memset(o + 0x20, 0, 4);
    o[0x24] = 0;
    memset(o + 0x28, 0, 0x14);
}

int RSpecialKind(int kind, int flags, uint32_t *out, uint8_t *flag, int (*fallback)(void))
{
    if (flags == 0 && (kind == 0x15 || kind == 0x1d)) {
        *flag = 1;
        *out = 4;
        return 0;
    }
    return fallback();
}

void RResetChain(uint8_t *o, void (*base)(uint8_t *), void (*fn)(uint8_t *, uint8_t *))
{
    base(o);
    uint8_t *e;
    memcpy(&e, o + 0x18c, sizeof e);
    while (e) {
        uint8_t *next;
        memcpy(&next, e + 4, sizeof next);
        memset(e + 0x2c, 0, sizeof(void *));
        fn(o, e);
        e = next;
    }
}

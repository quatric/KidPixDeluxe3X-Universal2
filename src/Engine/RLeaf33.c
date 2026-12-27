#include "RLeaf33.h"
#include <string.h>

static uint32_t w32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static int16_t g16(const uint8_t *o, int off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static void s16(uint8_t *o, int off, int16_t v)
{
    memcpy(o + off, &v, 2);
}
static void s32(uint8_t *o, int off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static uint32_t bs32(uint32_t v)
{
    return v >> 24 | (v & 0xff0000) >> 8 | (v & 0xff00) << 8 | v << 24;
}

int RFirstConvertible(void *owner, const uint32_t *items, int count, uint32_t arg,
                      short (*conv)(void *, uint32_t, uint32_t *),
                      uint32_t (*call)(void *, uint32_t, uint32_t, uint32_t))
{
    for (int i = 0; i != count; i++) {
        uint32_t out = 0;
        if (conv(owner, items[i], &out) != 0) return (int)call(owner, items[i], out, arg);
    }
    return 1;
}

int RBumpShort(uint8_t *o)
{
    s16(o, 0x2c, (int16_t)(g16(o, 0x2c) + 1));
    return 0;
}

void RStoreByteVia(uint8_t *const *slot, uint8_t v)
{
    if (*slot != NULL) **slot = v;
}

void RSetThreeClear(uint8_t *o, uint8_t *block, void (*tail)(void))
{
    s32(o, 4, 3);
    if (block != NULL) {
        s16(block, 0x144, 0);
        tail();
    }
}

void RSwapRefWord(uint8_t *o, uint32_t v, short (*refs)(uint32_t), void (*release)(uint32_t))
{
    uint32_t cur = w32(o, 0x50);
    if (cur != v) {
        if (cur != 0 && refs(cur) == 0) release(cur);
        s32(o, 0x50, v);
    }
}

int RStatusMapClear(uint8_t *o, int (*call)(void))
{
    int r = call();
    if (r == 0x2968 || r == 0x296c)
        s32(o, 0x14, 0);
    else if (r != 0)
        return r;
    s16(o, 0x12, 0);
    return 0;
}

void *RDrainChain(RChain **cur, RChain *const *end, void (*apply)(uint32_t))
{
    while (*end != *cur) {
        apply((*cur)->next->value);
        *cur = (*cur)->next;
    }
    return (void *)apply;
}

uint32_t RClearBothReturn(uint8_t *o, int flag, void (*a)(uint8_t *, int), void (*b)(uint8_t *, int))
{
    if (flag != 0 && o[0x35] != 0) {
        s32(o, 0x44, 0);
        a(o, 1);
        s32(o, 0x40, 0);
        b(o, 1);
    }
    return w32(o, 0x38);
}

const uint8_t *RRecordPayload(const uint32_t *rec)
{
    return rec[0] == 0x4d52434b ? (const uint8_t *)rec + 0x16 : NULL;
}

uint32_t RCachedWord(uint8_t *o, void *ctx, uint32_t (*get)(void *))
{
    if (w32(o, 0x14) == 0) s32(o, 0x14, get(ctx));
    return w32(o, 0x14);
}

int RReadVarCount(const void *src, uint16_t *out, int (*read)(const void *, void *, int))
{
    uint8_t b = 0;
    if (read(src, &b, 1) != 0) return 2;
    *out = b;
    if (b == 0xff) {
        uint16_t w = 0;
        if (read(src, &w, 2) != 0) return 5;
        *out = w;
    }
    return 0;
}

void RResizeFromWords(uint8_t *o, void (*resize)(uint8_t *, uint32_t))
{
    resize(o + 0x1a8, w32(o, 0xcc) * w32(o, 0x84));
    s32(o, 0x1c4, w32(o, 0x84));
}

void RStoreThenNotify(uint8_t *o, uint32_t v, void (*refresh)(uint8_t *), void (*notify)(uint8_t *, int, int, int))
{
    s32(o, 0xa4, v);
    if (o[0xe4] != 0) refresh(o);
    notify(o, 0xe, 0, 0);
}

const uint32_t *RWalkBigEndianPairs(void *owner, const uint32_t *p, void (*fn)(void *, uint32_t, uint32_t))
{
    uint32_t n = bs32(*p);
    p++;
    for (uint32_t i = 0; i < n; i++) {
        fn(owner, bs32(p[0]), bs32(p[1]));
        p += 2;
    }
    return p;
}

uint32_t ROrFour(uint32_t (*call)(void))
{
    return call() | 4;
}

void RFindThenAct(void *head, int id, int (*idOf)(const void *), void *(*next)(const void *), void (*act)(void))
{
    void *n = head;
    while (n != NULL && idOf(n) != id)
        n = next(n);
    if (n != NULL) act();
}

int REscapeCommand(void *obj, char key, void (*post)(void *, const uint32_t *))
{
    if (key == 0x1b) {
        uint32_t cmd = 0x573;
        post(obj, &cmd);
    }
    return 1;
}

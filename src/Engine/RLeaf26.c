#include "RLeaf26.h"
#include <string.h>

static uint32_t w32(const uint8_t *o, int off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static uint32_t bs32(uint32_t v)
{
    return v >> 24 | (v & 0xff0000) >> 8 | (v & 0xff00) << 8 | v << 24;
}
static uint16_t bs16(uint16_t v)
{
    return (uint16_t)(v << 8 | v >> 8);
}

int RSubTestAct(const uint8_t *o, void *sub, char (*test)(void *), void (*act)(void *))
{
    int nz = w32(o, 0x18) != 0;
    if (test(sub) != 0) act(sub);
    return nz;
}

void RBaseThenReleaseSlot(void *obj, void **slot, void (*base)(void *), void (*release)(void *))
{
    base(obj);
    if (*slot != NULL) release(*slot);
    *slot = NULL;
}

void RSetByteIfChanged(uint8_t *o, uint8_t v, void (*set)(uint32_t, uint8_t))
{
    if (o[0xfb] != v) {
        set(w32(o, 0x1c), v);
        o[0xfb] = v;
    }
}

uint8_t RModeToState(const uint8_t *o)
{
    uint32_t m = w32(o, 0x10);
    return m == 2 ? 3 : (uint8_t)(m == 0);
}

uint8_t *RCopyItems12(uint8_t *first, uint8_t *last, uint8_t *dst, char (*next)(uint8_t **, uint8_t **),
                      void (*copyOne)(uint8_t *, const uint8_t *))
{
    while (next(&first, &last) != 0) {
        copyOne(dst, first);
        first += 0xc;
        dst += 0xc;
    }
    return dst;
}

int RRetryResult(int (*base)(void), int (*call)(int, uint32_t))
{
    int r = base();
    if (r == 0 || r == -0x2692) {
        r = call(0, 0x3fd00000);
        if (r == 0) r = -0x2692;
    }
    return r;
}

uint32_t RStartWithCallback(RCallbackSlot *s, void *obj, void (*cb)(void *, const uint16_t *, void *), void *arg,
                            int (*start)(void *), uint32_t *err)
{
    s->cb = cb;
    s->arg = arg;
    s->active = 1;
    if (start(obj) == 0) {
        uint16_t code = 4;
        if (s->cb != NULL) s->cb(obj, &code, s->arg);
        *err = 0;
    } else {
        s->active = 0;
    }
    return *err;
}

void RFinishWithCallback(RCallbackSlot *s, void *obj, void (*stop)(void))
{
    stop();
    s->done = 0;
    s->active = 1;
    uint16_t code = 3;
    if (s->cb != NULL) s->cb(obj, &code, s->arg);
}

void RCallWithWordPair(const uint8_t *o, void *p, void (*call)(const uint8_t *, void *, const uint32_t[2]))
{
    uint32_t pair[2] = {w32(o, 0x5c), w32(o, 0x60)};
    call(o, p, pair);
}

int16_t RParseUntilBackslash(const char *s, int len, int *pos, int16_t (*parse)(const uint8_t *))
{
    uint8_t buf[64] = {0};
    *pos = 0;
    while (*pos < len && s[*pos] != '\\')
        (*pos)++;
    size_t n = (size_t)*pos < 63 ? (size_t)*pos : 63;
    memcpy(buf + 1, s, n);
    buf[0] = (uint8_t)*pos;
    return parse(buf);
}

void RByteSwapRecord(uint8_t *p, void (*swapWord)(uint8_t *), void (*swapItem)(uint8_t *))
{
    uint32_t w = bs32(w32(p, 0));
    memcpy(p, &w, 4);
    swapWord(p + 4);
    uint16_t a, b;
    memcpy(&a, p + 0xc, 2);
    a = bs16(a);
    memcpy(p + 0xc, &a, 2);
    memcpy(&b, p + 0xe, 2);
    b = bs16(b);
    memcpy(p + 0xe, &b, 2);
    for (int i = 0; i < b; i++)
        swapItem(p + 0x10 + i * 8);
}

uint32_t *RClaimPending(RPendNode *head, uint32_t key, int16_t v)
{
    for (RPendNode *n = head; n != NULL; n = n->next) {
        if (n->key == key && n->state == 0) {
            n->state = v;
            return &n->key;
        }
    }
    return NULL;
}

void RCheckThenDone(const uint8_t *o, void *p, int (*check)(const uint8_t *, void *, uint32_t, int),
                    void (*done)(void *, uint32_t, uint32_t))
{
    if (check(o, p, w32(o, 0x18), 0) == 0) done(p, w32(o, 0x18), w32(o, 0x14));
}

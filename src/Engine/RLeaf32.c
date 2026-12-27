#include "RLeaf32.h"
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

void RStoreLowShort(uint8_t *o, const uint32_t *p)
{
    s16(o, 0x7a, (int16_t)*p);
}

void RStoreWordAndMirror(uint8_t *o, uint32_t v, uint8_t *(*get)(int))
{
    s32(o, 0x1a4, v);
    if (g16(o, 0x180) != 0) {
        uint8_t *t = get(g16(o, 0x180));
        if (t != NULL) s32(t, 200, v);
    }
}

void RReleaseSlotClearShort(void **slot, int16_t *shortField, void (*release)(void *))
{
    if (*slot != NULL) {
        release(*slot);
        *slot = NULL;
        *shortField = 0;
    }
}

void RClampedSet(uint8_t *o, int16_t v, void (*apply)(uint8_t *, int))
{
    int16_t c = v < 0x101 ? v : 0x100;
    if (c < -0x100) c = -0x100;
    if (g16(o, 0x38) != 0) apply(o, c);
    s16(o, 0x28, c);
}

int RPointInBox(const uint8_t *o, const int16_t pt[2])
{
    if (g16(o, 0x96) == -1) return 0;
    if (pt[0] < g16(o, 0x9a) || g16(o, 0x9e) <= pt[0] || pt[1] < g16(o, 0x9c)) return 0;
    return pt[1] < g16(o, 0xa0);
}

void RStoreSizeClear(uint8_t *o, uint32_t p)
{
    int16_t hi = (int16_t)(p >> 16), lo = (int16_t)p;
    if (g16(o, 8) != lo || g16(o, 10) != hi) {
        s16(o, 10, hi);
        s16(o, 8, lo);
        s16(o, 0x14, 0);
    }
}

int RRenumberRange(void *owner, int lo, int hi, int delta, void *(*get)(void *, int16_t), void (*set)(void *, int, int))
{
    if (delta < 1) {
        delta += lo;
        for (int i = 0; i + lo <= hi; i++) {
            void *it = get(owner, (int16_t)(lo + i));
            if (it != NULL) set(it, delta, 0);
            delta++;
        }
    } else {
        delta += hi;
        for (int i = 0; lo <= hi - i; i++) {
            void *it = get(owner, (int16_t)(hi - i));
            if (it != NULL) set(it, delta, 0);
            delta--;
        }
    }
    return 0;
}

uint32_t ROrOverList(RListNode *s, int (*isZero)(uint32_t), uint32_t (*visit)(uint32_t))
{
    uint32_t r = 0;
    for (RListNode *n = s->next; n != s; n = n->next)
        if (isZero(n->value)) r |= visit(n->value);
    return r;
}

void RReleaseTwoSlots(uint8_t *o, uint32_t (*a)(uint32_t), void (*b)(uint32_t), void (*c)(uint32_t))
{
    for (int i = 0; i < 2; i++) {
        uint32_t h = w32(o, 0xf8 + i * 4);
        if (h != 0) {
            uint32_t g = a(h);
            b(g);
            c(g);
            s32(o, 0xf8 + i * 4, 0);
        }
    }
}

void RTwoWordCalls(const uint8_t *o, void (*first)(uint32_t, uint32_t), void (*second)(uint32_t, int, int, int))
{
    first(w32(o, 0x216), w32(o, 0x21a));
    second(w32(o, 0x64), 0, 0, 0);
}

int RKindDispatch(uint8_t *o, uint32_t a, int16_t kind, uint32_t flags, uint32_t b,
                  void (*cb1)(uint8_t *, uint32_t, uint32_t, uint32_t), void (*cb2)(uint8_t *))
{
    o[0x71] = 0;
    if (kind == 2) {
        if ((o[0x8a] & 0x80) == 0 || (flags & 1) != 0) return 0;
    } else {
        s16(o, 0x6e, 0);
        s16(o, 0x6c, 0);
        if ((o[0x8a] & 0x80) == 0) {
            cb1(o, a, flags, b);
            return 1;
        }
    }
    cb2(o);
    return 1;
}

void RCallTailSet(uint8_t *o, void (*call)(uint8_t *), void (*tail)(void))
{
    call(o);
    tail();
    s16(o, 0x9a, 1);
}

RListNode *RFindListNode(RListNode *first, RListNode *last, const uint32_t key[2],
                         char (*match)(uint32_t, const uint32_t[2]))
{
    uint32_t k[2] = {key[0], key[1]};
    for (RListNode *n = first; n != last; n = n->next)
        if (match(n->value, k) != 0) return n;
    return last;
}

void RStoreMade(uint8_t *o, uint32_t p, uint32_t (*make)(uint8_t *, uint32_t, uint32_t))
{
    s32(o, 0x7c, make(o, 0x4c93, p));
}

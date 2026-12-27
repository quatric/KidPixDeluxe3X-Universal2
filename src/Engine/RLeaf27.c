#include "RLeaf27.h"
#include <stdlib.h>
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

int RForEachEntryCall(const uint8_t *o, const uint8_t *base, uint32_t a, uint16_t b, uint32_t c, uint32_t d,
                      void *(*resolve)(uint32_t), void (*call)(void *, uint32_t, uint16_t, uint32_t, uint32_t))
{
    if (base != NULL) {
        for (int16_t i = 0; i < g16(o, 0x90); i++) {
            uint32_t h = w32(base + i * 0xb8, 0x98);
            void *t = h != 0 ? resolve(h) : NULL;
            if (t != NULL) call(t, a, b, c, d);
        }
    }
    return 1;
}

void RNotifyMatchingItems(uint8_t *const *begin, uint8_t *const *end, uint8_t *self, int id,
                          void (*hit)(uint8_t *, int))
{
    if (id == 0) return;
    for (uint8_t *const *p = begin; p != end; p++) {
        uint8_t *it = *p;
        if (it != self && id == g16(it, 0x166) && g16(it, 0x180) != 0) hit(it, 3);
    }
}

void RReleaseVirtualSlot(void **slot, void (*release)(void *))
{
    if (*slot != NULL) release(*slot);
    *slot = NULL;
}

void RSetShortUnlessLocked(uint8_t *o, int16_t v, int want, void (*notify)(void))
{
    if (g16(o, 0x10) != -1) {
        s16(o, 0x10, v);
        if (want != 0 && w32(o, 0xc) != 0) notify();
    }
}

int16_t RCachedShort(uint8_t *o, int16_t (*get)(uint32_t))
{
    if (w32(o, 0x40) != 0 && g16(o, 0x4e) == 0) {
        s16(o, 0x4c, get(w32(o, 0x40)));
        s16(o, 0x4e, 1);
    }
    return g16(o, 0x4c);
}

int RResultIsTwo(int (*call)(void))
{
    return call() == 2;
}

void RModeOrRun(const uint8_t *o, int flag, void (*alt)(void), void (*run)(uint32_t, int, int, int))
{
    if (g16(o, 0x3dc) == 0x58) {
        alt();
        return;
    }
    run(w32(o, 0x58), 2, 0, flag == 0 ? 3 : 2);
}

int RFindIndexByNumber(int count, int key, const char *(*str)(int))
{
    for (int i = 0; i < count; i++)
        if ((int16_t)atoi(str(i)) == (int16_t)key) return i;
    return 3;
}

void RThrottledAct(uint8_t *o, uint32_t p, uint32_t (*now)(void), void (*act)(uint8_t *, uint32_t))
{
    if (w32(o, 0xf4) < now()) {
        act(o, p);
        s16(o, 0x22, (int16_t)(p >> 16));
        s16(o, 0x20, (int16_t)p);
        s32(o, 0xf4, now() + 100);
    }
}

int RDecrementThenRefresh(uint8_t *o, void (*refresh)(uint8_t *))
{
    if (g16(o, 0xfa4) != 0) {
        s16(o, 0xfa4, (int16_t)(g16(o, 0xfa4) - 1));
        refresh(o);
        return 0;
    }
    return 2;
}

void RFlagToShort(const int32_t *flag, uint8_t *target)
{
    if (*flag == 1) s16(target, 0x18, 1);
}

void RPushBack12(RVec12 *v, const uint8_t *item, void (*grow)(RVec12 *, const uint8_t *),
                 void (*construct)(uint8_t *, const uint8_t *))
{
    if (v->end == v->cap) {
        grow(v, item);
        return;
    }
    if (v->end != NULL) construct(v->end, item);
    v->end += 0xc;
}

int RAdoptFound(void **slot, void *a, void *b, void *(*find)(void *, void *), void (*act)(void *))
{
    void *p = find(a, b);
    if (p != NULL) {
        *slot = p;
        act(p);
    }
    return p != NULL;
}

int RSetAttr(uint8_t *o, int code, const uint8_t *in, int (*base)(void))
{
    if (code == 64000)
        memmove(o + 0x110, in, 0xc);
    else if (code != 0xfa03)
        return base();
    else
        o[0x150] = *in;
    return 0;
}

int RAttrInfo(int code, int sub, uint32_t *size, uint8_t *flag, int (*base)(void))
{
    if (code != 0xfa01 || sub != 1) return base();
    *size = 4;
    *flag = 1;
    return 0;
}

int RGuardedTargetCall(const void *target, uint32_t last, int (*call)(void))
{
    return (target != NULL && last != 0) ? call() : -50;
}

int16_t RRecordShort(const uint32_t *rec)
{
    return rec[0] == 0x4d52434b ? (int16_t)rec[5] : 0;
}

uint8_t *RCopyStateRecord(uint8_t *d, const uint8_t *s, void (*subCopy)(uint8_t *, const uint8_t *))
{
    memmove(d + 4, s + 4, 0xc);
    s32(d, 0x10, w32(s, 0x10));
    s32(d, 0x14, w32(s, 0x14));
    s16(d, 0x18, g16(s, 0x18));
    subCopy(d + 0x1c, s + 0x1c);
    s32(d, 0x2c, w32(s, 0x2c));
    s32(d, 0x30, w32(s, 0x30));
    s32(d, 0x3c, w32(s, 0x3c));
    s32(d, 0x34, w32(s, 0x34));
    return d;
}

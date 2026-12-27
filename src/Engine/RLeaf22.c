#include "RLeaf22.h"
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

int RGuardedHandleCall(uint32_t guard, int (*call)(void))
{
    return guard != 0 ? call() : -50;
}

void RFnOnThreeHandles(const uint8_t *o, void (*fn)(uint32_t, int, int))
{
    static const int offs[3] = {0x4c, 0x50, 0x54};
    for (int i = 0; i < 3; i++)
        if (w32(o, offs[i]) != 0) fn(w32(o, offs[i]), 1, 1);
}

int RCloseEvent(uint8_t *o, uint32_t code, int (*base)(void), void (*quit)(uint32_t))
{
    if (code != 0x636c6f73) return base();
    int16_t three = 3;
    memcpy(o + 0x38, &three, 2);
    quit(w32(o, 0x10));
    return 0;
}

int RDialogResultEvent(uint8_t *o, uint32_t code, void (*quit)(uint32_t))
{
    int16_t r;
    if (code == 0x6e6f7421)
        r = 2;
    else if (code == 0x6f6b2020)
        r = 1;
    else
        return -10898;
    memcpy(o + 0x38, &r, 2);
    quit(w32(o, 0x10));
    return 0;
}

uint32_t RBaseThenNotifyChild(void *child, uint32_t (*base)(void), void (*notify)(void *, int, int))
{
    uint32_t r = base();
    if (child != NULL) notify(child, 0, -5);
    return r;
}

int RCheckedAct(void *(*get)(void), short (*check)(void *), void (*act)(void *))
{
    if (check(get()) != 0) act(get());
    return 0;
}

void RSetControlValueCached(uint8_t *o, uint32_t v, void (*enter)(void), void (*leave)(void),
                            void (*set)(uint32_t, int16_t), short (*get)(uint32_t))
{
    uint32_t ctl = w32(o, 0x44);
    if (w32(o, 0x50) != v && ctl != 0) {
        enter();
        set(ctl, (int16_t)v);
        int32_t back = get(ctl);
        memcpy(o + 0x50, &back, 4);
        leave();
    }
}

int RAddToMaximum(uint8_t *o, void *src, short (*count)(void *, int32_t *), int32_t (*getMax)(uint32_t),
                  void (*setMax)(uint32_t, int32_t))
{
    int32_t n = 1;
    short r = count(src, &n);
    if (r == 0) setMax(w32(o, 0x44), getMax(w32(o, 0x44)) + n);
    return r;
}

int RResetMaximum(uint8_t *o, void *src, short (*count)(void *, int32_t *), void (*setMax)(uint32_t, int32_t),
                  void (*setValue)(uint32_t, int32_t))
{
    int32_t n = 1;
    short r = count(src, &n);
    if (r == 0) setMax(w32(o, 0x44), n);
    setValue(w32(o, 0x44), 0);
    memset(o + 0x50, 0, 4);
    return r;
}

uint32_t RPartRegion(const uint8_t *o, int code, uint32_t (*base)(void), void (*rectRgn)(RRect16),
                     void (*emptyRgn)(void))
{
    if (code == 0x23) {
        int all = 1;
        for (int off = 0x58; off <= 0x78; off += 4)
            if (w32(o, off) == 0) all = 0;
        if (all) {
            RRect16 r = {(int16_t)(g16(o, 0x14) + 0x1e), (int16_t)(g16(o, 0x16) + 0x39), (int16_t)(g16(o, 0x18) - 0x31),
                         (int16_t)(g16(o, 0x1a) - 0x37)};
            if (r.bottom <= r.top || r.right <= r.left)
                emptyRgn();
            else
                rectRgn(r);
            return 0;
        }
    }
    return base();
}

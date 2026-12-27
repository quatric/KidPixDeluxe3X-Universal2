#include "RLeaf67.h"
#include <stdlib.h>
#include <string.h>

static uint32_t rd32(const uint8_t *o, size_t off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}
static void wr32(uint8_t *o, size_t off, uint32_t v)
{
    memcpy(o + off, &v, 4);
}
static int16_t rd16(const uint8_t *o, size_t off)
{
    int16_t v;
    memcpy(&v, o + off, 2);
    return v;
}
static void wr16(uint8_t *o, size_t off, int16_t v)
{
    memcpy(o + off, &v, 2);
}

void RDropRef67(RRef67 *r, void (*release)(uint32_t, uint32_t))
{
    if (!r) return;
    if (--r->count == 0) release(r->b, r->a);
    free(r);
}

void RCallWithSelf(uint8_t *obj, void (*call)(uint32_t, uint8_t *))
{
    uint32_t w = rd32(obj, 0xc);
    if (w) call(w, obj);
}

void RZeroColorFields(uint8_t *obj)
{
    wr16(obj, 0x100, 0);
    wr16(obj, 0x102, 0);
    wr32(obj, 0x104, 0);
    wr32(obj, 0x108, 0);
    obj[0] = 0;
}

static uint32_t recCount(const uint8_t *obj, void (*prepare)(const uint8_t *))
{
    prepare(obj);
    return (rd32(obj, 0x4c) - rd32(obj, 0x48)) / 0x18;
}

uint32_t RRecCount24(const uint8_t *obj, void (*prepare)(const uint8_t *))
{
    return recCount(obj, prepare);
}

uint32_t RRecWordAt(const uint8_t *obj, uint32_t idx, void (*prepare)(const uint8_t *), uint32_t (*rd)(uint32_t))
{
    uint32_t n = recCount(obj, prepare);
    if (idx < n) return rd(rd32(obj, 0x48) + 4 + idx * 0x18);
    return 0;
}

uint32_t RRecCallAt(const uint8_t *obj, uint32_t idx, void (*prepare)(const uint8_t *), uint32_t (*call)(void))
{
    uint32_t n = recCount(obj, prepare);
    return idx < n ? call() : 0;
}

void RCopyShortName(char *dst, const char *s)
{
    if ((int16_t)strlen(s) < 0x1f) strcpy(dst, s);
}

uint32_t RMoveFromOffset(int start, size_t n, void *dst, const uint8_t *const *base, const int *off)
{
    if ((int)n > 0) memmove(dst, *base + *off + start, n);
    return 0;
}

void RStorePairNotify(uint8_t *obj, const uint32_t pt[2], size_t notifyOff, uint32_t (*getter)(void),
                      void (*notify)(uint32_t, uint32_t, const uint32_t *))
{
    wr32(obj, 0x20, pt[0]);
    wr32(obj, 0x24, pt[1]);
    uint32_t w = rd32(obj, notifyOff);
    if (w) notify(getter(), w, pt);
}

uint32_t RCallIfWord40(const uint8_t *obj, uint32_t (*call)(uint32_t))
{
    uint32_t w = rd32(obj, 0x40);
    return w ? call(w) : 0;
}

void RGuardedRun67(uint8_t *obj, void *arg, void (*enter)(void), void (*leave)(void), void (*run)(void *))
{
    wr16(obj, 0x26, 1);
    if (rd16(obj, 0x24) == 0) enter();
    run(arg);
    wr16(obj, 0x26, 0);
    if (rd16(obj, 0x24) == 0) leave();
}

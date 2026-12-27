#include "RLeaf24.h"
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

uint32_t RPackShorts(int16_t hi, int16_t lo)
{
    return ((uint32_t)(uint16_t)hi << 16) | (uint16_t)lo;
}

void RInflatedRectInto(uint32_t w0, uint32_t w1, uint32_t dst[2])
{
    dst[0] = RPackShorts((int16_t)((w0 >> 16) - 0xb), (int16_t)(w0 - 0x10));
    dst[1] = RPackShorts((int16_t)((w1 >> 16) + 0xb), (int16_t)(w1 + 0x10));
}

void RInflateToResolved(const uint8_t *src, size_t dstOff, uint8_t *(*get)(int))
{
    if (src != NULL && g16(src, 0x180) != 0) {
        uint8_t *d = get(g16(src, 0x180));
        uint32_t out[2];
        RInflatedRectInto(w32(src, 0x150), w32(src, 0x154), out);
        s32(d, (int)dstOff, out[0]);
        s32(d, (int)dstOff + 4, out[1]);
    }
}

void RMoveByDelta(uint8_t *o, const int16_t pos[2], uint8_t *owner, void (*child)(uint32_t, const int16_t[2]),
                  void (*notify)(void))
{
    int16_t dy = (int16_t)(pos[1] - g16(o, 0xaa));
    int16_t dx = (int16_t)(pos[0] - g16(o, 0xa8));
    s16(o, 0xa0, (int16_t)(g16(o, 0xa0) + dx));
    s16(o, 0xa4, (int16_t)(g16(o, 0xa4) + dx));
    s16(o, 0xa2, (int16_t)(g16(o, 0xa2) + dy));
    s16(o, 0xa6, (int16_t)(g16(o, 0xa6) + dy));
    s16(o, 0xac, 1);
    memcpy(o + 0xa8, pos, 4);
    if (w32(o, 0x78) != 0) child(w32(o, 0x78), pos);
    if (w32(o, 0x98) != 0) {
        memcpy(owner + 0x1a8, pos, 4);
        s16(owner, 0x1ac, 1);
        notify();
    }
}

void RSetRectNotify(uint8_t *o, const uint32_t rect[2], void (*notify)(void))
{
    s32(o, 0xa0, rect[0]);
    s32(o, 0xa4, rect[1]);
    if (w32(o, 0x98) != 0) notify();
}

void RHidePanel(uint8_t *o, uint32_t owner, void (*hide)(uint32_t), void (*show)(uint32_t, int, int))
{
    if (g16(o, 0x82) != 0) {
        hide(owner);
        show(w32(o, 0x78), 1, 0);
        s16(o, 0x82, 0);
        s16(o, 0x7c, -1);
    }
}

void RShowPanel(uint8_t *o, uint32_t owner, int flag, void (*a)(uint32_t, int), void (*b)(uint32_t), void (*c)(void))
{
    if (g16(o, 0x82) == 0) {
        a(w32(o, 0x78), 0);
        s16(o, 0x82, 1);
        b(owner);
        if (flag != 0) c();
    }
}

void RStoreAndForward(uint8_t *o, uint32_t v, int want, uint8_t *(*get)(int), void (*notify)(void))
{
    s32(o, 0xb0, v);
    if (g16(o, 0x74) != 0) {
        uint8_t *t = get(g16(o, 0x74));
        if (t != NULL) s32(t, 200, v);
    }
    if (want != 0 && w32(o, 0x98) != 0) notify();
}

void RSetAllFlags(const uint8_t *o, int flag, int (*first)(void), uint8_t *(*item)(int))
{
    int idx = first();
    for (int16_t i = 0; i < g16(o, 0x6a); i++, idx++)
        s16(item(idx), 0x14a, (int16_t)(flag != 0));
}

void RToggleHandle(const uint8_t *o, int flag, void (*on)(void), void (*off)(void))
{
    if (w32(o, 0xa00) == 0) return;
    if (flag != 0)
        on();
    else
        off();
}

void RModeLocked(uint8_t *o, void (*lock)(uint32_t, int, int), void (*tail)(void))
{
    s16(o, 0xb94, 0x47b7);
    if (w32(o, 0xb50) != 0) lock(w32(o, 0xb50), 1, 0);
    tail();
}

void RModeUnlocked(uint8_t *o, void (*unlock)(uint32_t, int), void (*tail)(void))
{
    s16(o, 0xb94, 0x47b4);
    if (w32(o, 0xb50) != 0) unlock(w32(o, 0xb50), 0);
    tail();
}

void RForThreeWords(uint8_t *o, int needMode, void (*each)(uint8_t *, uint32_t), void (*toggle)(uint8_t *, int))
{
    if (g16(o, 0xb4e) == 0) return;
    if (needMode && g16(o, 0xb94) != 0x47b4) return;
    each(o, w32(o, 0x9f0));
    each(o, w32(o, 0x9f4));
    each(o, w32(o, 0x9f8));
    toggle(o, needMode ? 0 : 1);
}

void RInitCountRecord(uint8_t rec[0x1c])
{
    memset(rec, 0, 0x1c);
    s16(rec, 8, 1);
    s16(rec, 0xe, 1);
}

void RReplaceRetained(uint8_t *o, uint32_t src, void (*release)(uint32_t), uint32_t (*conv)(uint32_t))
{
    if (w32(o, 0xb8) != 0) {
        release(w32(o, 0xb8));
        s32(o, 0xb8, 0);
    }
    s32(o, 0xb8, conv(src));
}

void RReplaceWordAt(uint32_t *begin, uint32_t *end, int idx, uint32_t v, uint32_t refreshHandle, void (*drop)(int),
                    void (*refresh)(uint32_t))
{
    if (idx >= 0 && (size_t)idx < (size_t)(end - begin)) {
        drop(idx);
        begin[idx] = v;
        if (refreshHandle != 0) refresh(refreshHandle);
    }
}

#include "RLeaf21.h"
#include <string.h>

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

/* Reads rgb at rgb, converts and stores h, s, v at hsvOff, hsvOff + 2, hsvOff + 4. */
static void load(uint8_t *o, RRgbToHsv f, int rgb, int hsvOff)
{
    int16_t h, s, v;
    f(o[rgb], o[rgb + 1], o[rgb + 2], &h, &s, &v);
    s16(o, hsvOff, h);
    s16(o, hsvOff + 2, s);
    s16(o, hsvOff + 4, v);
}

void RPickerHueShiftA(uint8_t *o, RRgbToHsv toHsv, RHsvToRgb toRgb)
{
    load(o, toHsv, 0x110, 0x25c);
    uint16_t add = (g16(o, 0x17c) == 0 ? 0xfed4 : 0) + 0x14a;
    int16_t h = (int16_t)(uint16_t)(add + (uint16_t)g16(o, 0x25c));
    s16(o, 0x25c, h);
    toRgb(h % 0x168, g16(o, 0x25e), g16(o, 0x260), o + 0x113, o + 0x114, o + 0x115);
}

void RPickerHueShiftB(uint8_t *o, RRgbToHsv toHsv, RHsvToRgb toRgb)
{
    load(o, toHsv, 0x110, 0x25c);
    int16_t h = (int16_t)(uint16_t)(g16(o, 0x25c) + 0xb4);
    s16(o, 0x25c, h);
    toRgb(h % 0x168, g16(o, 0x25e), g16(o, 0x260), o + 0x113, o + 0x114, o + 0x115);
}

void RPickerComplement(uint8_t *o, RRgbToHsv toHsv, RHsvToRgb toRgb)
{
    load(o, toHsv, 0x1f4, 0x1fc);
    int16_t h = g16(o, 0x1fc);
    int16_t h2 = (int16_t)(uint16_t)(h + 0xb4);
    s16(o, 0x1fc, h2);
    if (h2 > 0x167) h2 = (int16_t)(uint16_t)(h - 0xb4);
    toRgb(h2, g16(o, 0x1fe), g16(o, 0x200), o + 0x1f4, o + 0x1f5, o + 0x1f6);
    if (g16(o, 0x1ca) != 0) {
        o[0x1f4] = ~o[0x1f4];
        o[0x1f5] = ~o[0x1f5];
        o[0x1f6] = ~o[0x1f6];
    }
}

void RPickerQuantiseValue(uint8_t *o, RRgbToHsv toHsv, RHsvToRgb toRgb)
{
    load(o, toHsv, 0x1f4, 0x1fc);
    int v = g16(o, 0x200), r;
    uint16_t q;
    if (g16(o, 0x1ca) == 0) {
        r = v + 0x40;
        if (r < 0) r = v + 0x7f;
        q = (uint16_t)r & 0xffc0;
    } else {
        r = v + 0x10;
        if (r < 0) r = v + 0x1f;
        q = (uint16_t)r & 0xfff0;
    }
    uint16_t out = 0xff;
    if ((int16_t)q < 0x100) out = q;
    s16(o, 0x200, (int16_t)out);
    toRgb(g16(o, 0x1fc) % 0x168, g16(o, 0x1fe), (int16_t)out, o + 0x1f4, o + 0x1f5, o + 0x1f6);
}

void RPickerSkinTone(uint8_t *o, RRgbToHsv toHsv, RHsvToRgb toRgb)
{
    load(o, toHsv, 0x1f4, 0x1fc);
    s16(o, 0x1fc, 0x1b);
    s16(o, 0x1fe, 0x7f);
    if (g16(o, 0x200) < 0xf0) s16(o, 0x200, (int16_t)(g16(o, 0x200) + 0x10));
    toRgb(g16(o, 0x1fc), g16(o, 0x1fe), g16(o, 0x200), o + 0x1f4, o + 0x1f5, o + 0x1f6);
}

static int16_t fold(int16_t v)
{
    if (v > 0x7f) v = (int16_t)(0xff - v);
    v = (int16_t)(v * 2);
    if (v < 0) return 0;
    if (v > 0xff) return 0xff;
    return v;
}

void RPickerFoldValue(uint8_t *o, RRgbToHsv toHsv, RHsvToRgb toRgb)
{
    load(o, toHsv, 0x1f4, 0x1fc);
    s16(o, 0x200, fold(g16(o, 0x200)));
    toRgb(g16(o, 0x1fc), g16(o, 0x1fe), g16(o, 0x200), o + 0x1f4, o + 0x1f5, o + 0x1f6);
}

void RPickerFoldValueB(uint8_t *o, RRgbToHsv toHsv, RHsvToRgb toRgb)
{
    load(o, toHsv, 0x110, 0x25c);
    s16(o, 0x260, fold(g16(o, 0x260)));
    toRgb(g16(o, 0x25c) % 0x168, g16(o, 0x25e), g16(o, 0x260), o + 0x113, o + 0x114, o + 0x115);
}

void RPickerInvertOpposite(uint8_t *o, RRgbToHsv toHsv, RHsvToRgb toRgb)
{
    if (g16(o, 0x1ca) != 0) {
        load(o, toHsv, 0x1f4, 0x1fc);
        int16_t h = g16(o, 0x1fc);
        int16_t h2 = (int16_t)(uint16_t)(h + 0xb4);
        s16(o, 0x1fc, h2);
        if (h2 > 0x167) h2 = (int16_t)(uint16_t)(h - 0xb4);
        toRgb(h2, g16(o, 0x1fe), g16(o, 0x200), o + 0x1f4, o + 0x1f5, o + 0x1f6);
    }
    o[0x1f4] = ~o[0x1f4];
    o[0x1f5] = ~o[0x1f5];
    o[0x1f6] = ~o[0x1f6];
}

void RReleaseThreeHandles(uint8_t *o, void (*release)(uint32_t))
{
    static const int offs[3] = {0x14, 0x18, 0x24};
    for (int i = 0; i < 3; i++) {
        uint32_t h;
        memcpy(&h, o + offs[i], 4);
        if (h != 0) {
            release(h);
            h = 0;
            memcpy(o + offs[i], &h, 4);
        }
    }
}

void RRunTrampoline(RTrampoline *t, void *cb)
{
    if (t->fn(cb, t, t) != 0) t->result = -1;
}

int RHandleTest(const uint8_t *o, short (*test)(uint32_t))
{
    uint32_t h;
    memcpy(&h, o + 0x154, 4);
    return h != 0 && test(h) != 0;
}

uint32_t RPrevItem(RDequeCursor *c, void (*refill)(RDequeCursor *))
{
    if (c->first == c->cur) refill(c);
    return c->cur[-1];
}

void RReplaceOwned(void **slot, void *next, void (*release)(void *))
{
    if (*slot != next) {
        if (*slot != NULL) release(*slot);
        *slot = next;
    }
}

void *RLazyCreate(void **slot, void *(*create)(void))
{
    if (*slot == NULL) *slot = create();
    return *slot;
}

short RReleaseHandleThenBase(uint8_t *o, short (*test)(uint32_t), void (*a)(uint32_t), void (*b)(uint32_t),
                             short (*base)(uint8_t *))
{
    uint32_t h;
    memcpy(&h, o + 0x154, 4);
    if (h != 0) {
        if (test(h) != 0) a(h);
        b(h);
        h = 0;
        memcpy(o + 0x154, &h, 4);
    }
    return base(o);
}

void RSetRetainedTitle(uint8_t *o, uint32_t str, void (*rel)(uint32_t), uint32_t (*retain)(uint32_t),
                       void (*title)(void))
{
    uint32_t cur;
    memcpy(&cur, o + 0x1c, 4);
    if (cur != 0) {
        rel(cur);
        cur = 0;
        memcpy(o + 0x1c, &cur, 4);
    }
    if (str != 0) {
        cur = retain(str);
        memcpy(o + 0x1c, &cur, 4);
        title();
    }
}

int RSetTitleFromTag(uint8_t *o, int tag, const uint32_t *data, void (*setTitle)(uint8_t *, uint32_t))
{
    if (tag == 0x63667374 && data != NULL) {
        setTitle(o, *data);
        return 0;
    }
    return -50;
}

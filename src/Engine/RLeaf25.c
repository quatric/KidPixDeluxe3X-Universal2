#include "RLeaf25.h"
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

int RShortNonZero(short (*call)(void))
{
    return call() != 0;
}

void RSwapSlotWords(uint8_t *o, unsigned a, unsigned b, void (*refresh)(uint32_t, int), void (*finish)(void))
{
    if (a < 6 && b < 6) {
        uint32_t x = w32(o, 0x98 + (int)a * 4), y = w32(o, 0x98 + (int)b * 4);
        if (x != 0 && y != 0) {
            s32(o, 0x98 + (int)a * 4, y);
            s32(o, 0x98 + (int)b * 4, x);
            refresh(w32(o, 0x98 + (int)a * 4), 0);
            finish();
        }
    }
}

void RClosePanel(uint8_t *o, uint8_t *target, void (*release)(uint32_t), void (*show)(uint8_t *, int, int))
{
    if (w32(o, 0x1c) != 0) release(w32(o, 0x1c));
    s16(o, 0x1a, 0);
    target[0xc0] = 1;
    show(target, 1, 0);
}

void RReleaseHandleRec(RHandleRec *r, void (*release)(void *, uint32_t))
{
    if (r->handle != NULL) {
        release(r->handle, r->extra);
        r->handle = NULL;
    }
}

void RForEachCounted(const uint8_t *o, void *const *items, void (*fn)(void *))
{
    for (int16_t i = 0; i < g16(o, 0x4c); i++)
        fn(items[i]);
}

void RSetOwnerWord(uint8_t *o, uint32_t v, void (*release)(uint32_t), uint32_t (*get)(int),
                   short (*attach)(uint32_t, uint32_t, int, int))
{
    s32(o, 0x3c, v);
    s16(o, 0x16, v != 0);
    s16(o, 0x48, v == 0);
    if (g16(o, 0x16) == 0 && w32(o, 0x40) != 0 && g16(o, 0x4a) != 0) {
        release(w32(o, 0x40));
        s16(o, 0x4a, 0);
    }
    if (attach(get(1), w32(o, 0x3c), 0, 0) == 0) s16(o, 0x36, 0);
}

char *RStrDupWith(const char *s, void *(*alloc)(size_t))
{
    if (s == NULL) return NULL;
    char *p = alloc(strlen(s) + 1);
    if (p != NULL) strcpy(p, s);
    return p;
}

void *RFindNodeById(void *head, int id, int (*idOf)(const void *), void *(*next)(const void *))
{
    void *n = head;
    while (n != NULL && idOf(n) != id)
        n = next(n);
    return n;
}

int16_t *RFindShortItem(int16_t *const *items, int count, int16_t key)
{
    for (int i = 0; i != count; i++)
        if (*items[i] == key) return items[i];
    return NULL;
}

uint32_t RDerefOrZero(const uint32_t *p)
{
    return p != NULL ? *p : 0;
}

int RGetByTag(uint32_t tag, void *out, uint32_t (*get)(void))
{
    if (tag == 0x746d7363) {
        uint32_t v = get();
        memcpy(out, &v, 4);
        return 0;
    }
    if (tag != 0x75636667) return -50;
    *(uint8_t *)out = 0;
    return 0;
}

int RGetAttr(const uint8_t *o, int code, int sub, void *out, int (*base)(void))
{
    if (code == 0x1a) {
        uint32_t v = w32(o, 0x124);
        memcpy(out, &v, 4);
        return 0;
    }
    if (code != 64000) return base();
    if (sub == 1) memmove(out, o + 0x11a, 8);
    return 0;
}

int RClearAndReset(uint8_t *o, void (*reset)(uint8_t *, int, int, int))
{
    s16(o, 0xa2, 0);
    reset(o, 0, 0, 0);
    return 0;
}

void RClearFlagThenTwo(uint8_t *o, void (*a)(uint8_t *), void (*b)(void))
{
    if (o[0x20] != 0) {
        o[0x20] = 0;
        a(o);
        b();
    }
}

void RCacheByKey(uint32_t **slot, const uint32_t *key, uint32_t *(*make)(const uint32_t *))
{
    if (key == NULL)
        *slot = NULL;
    else if (*slot == NULL || **slot != *key)
        *slot = make(key);
}

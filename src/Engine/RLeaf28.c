#include "RLeaf28.h"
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

int RTrySetShort(uint8_t *o, int16_t v, int (*check)(uint8_t *))
{
    int16_t old = g16(o, 0x14);
    if (old != v) {
        s16(o, 0x14, v);
        if (check(o) != 0) {
            s16(o, 0x14, old);
            return 0;
        }
    }
    return 1;
}

uint32_t RSelectedOrWord(const uint8_t *o, uint32_t (*call)(void))
{
    return o[0x20] != 0 ? call() : w32(o, 0x1c);
}

void RDefaultThirdArg(const uint8_t *o, uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                      void (*call)(const uint8_t *, uint32_t, uint32_t, uint32_t, uint32_t, int))
{
    if (c == 0) c = w32(o, 0x44);
    call(o, a, b, c, d, 0);
}

int RHandleHasWord(const uint32_t *const *p)
{
    return *p != NULL && (*p)[1] != 0;
}

void RFreeBufUnlessAlt(RBufRec *b, int flag, void (*alt)(void))
{
    if (flag != 0) {
        alt();
        return;
    }
    if (b->cap != 0 && b->data != NULL) {
        free(b->data);
        b->data = NULL;
        b->len = 0;
        b->cap = 0;
    }
}

int RIsRegionTag(uint32_t h, short (*check)(uint32_t), const uint32_t *(*resolve)(uint32_t))
{
    if (check(h) == 0) return 0;
    uint32_t t = *resolve(h);
    return t == 0x52474e20 || t == 0x72676e52;
}

int RCountSelected(char (*sel)(int, int16_t[2]))
{
    int16_t cell[2] = {0, 0};
    int n = 0;
    while (sel(1, cell) != 0) {
        cell[0]++;
        n++;
    }
    return n;
}

int RFindPackedEntry(const uint8_t *table, const uint8_t *name, unsigned minLen, uint32_t *out,
                     int (*cmp)(const uint8_t *, const uint8_t *, unsigned))
{
    if (table == NULL) return 0x29d5;
    const uint8_t *e = table + 10;
    for (int n = g16(table, 8); n > 0; n--) {
        unsigned len = e[4];
        if (minLen <= len && cmp(name, e + 5, len) == 0) {
            *out = w32(e, 0);
            return 0;
        }
        e += (len + 6) & ~1u;
    }
    return 0x29d5;
}

void RIfByteSet(const uint8_t *o, void (*call)(void))
{
    if (o[0xf9] != 0) call();
}

void RIfWordSet(const uint8_t *o, void (*call)(void))
{
    if (w32(o, 4) != 0) call();
}

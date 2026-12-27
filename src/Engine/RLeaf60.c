#include "RLeaf60.h"
#include <string.h>

void RDigitReduceGuarded(int has, uint32_t *word, uint32_t v, void (*refresh)(void))
{
    if (has) {
        *word = v;
        while (*word >= 100)
            *word /= 10;
        refresh();
    }
}

void RSkipPairEntries(const uint8_t *base, uint32_t *pos)
{
    uint32_t p = *pos + 2;
    uint8_t n = base[p];
    *pos = *pos + 3;
    for (uint32_t i = 0; i != n; i++)
        *pos += 2;
}

void RRemoveWordClear(uint32_t *b, uint32_t *e, uint32_t v, uint32_t *current, void (*erase)(uint32_t *at))
{
    for (; b != e; b++) {
        if (*b == v) {
            erase(b);
            if (current != NULL && v == *current) *current = 0;
            return;
        }
    }
}

int RGetEntry3(int16_t *const *items, uint32_t count, int16_t id, int16_t *a, int16_t *b)
{
    for (uint32_t i = 0; i != count; i++) {
        int16_t *e = items[i];
        if (e[0] == id) {
            *a = e[1];
            *b = e[2];
            return 0;
        }
    }
    return -1;
}

int RSetEntry3(int16_t *const *items, uint32_t count, int16_t id, int16_t a, int16_t b, int16_t *dirty)
{
    for (uint32_t i = 0; i != count; i++) {
        int16_t *e = items[i];
        if (e[0] == id) {
            if (a == 0) a = e[1];
            e[1] = a;
            if (b == 0) b = e[2];
            e[2] = b;
            *dirty = 1;
            return 0;
        }
    }
    return -1;
}

uint32_t *RPartitionWords(uint32_t *first, uint32_t *last, uint32_t pivot,
                          char (*less)(const uint32_t *a, const uint32_t *b))
{
    for (;;) {
        uint32_t *p;
        do {
            p = first;
            first = p + 1;
        } while (less(p, &pivot) != 0);
        do {
            last--;
        } while (less(&pivot, last) != 0);
        if (last <= p) return p;
        uint32_t t = *p;
        *p = *last;
        *last = t;
        first = p + 1;
    }
}

void RSilenceFill(RBufDesc *d, uint32_t count, uint32_t flags)
{
    uint8_t v = (flags & 5) == 0 ? 0x80 : 0;
    for (uint32_t i = 0; i < count; i++)
        if (d[i].data != NULL && d[i].bytes != 0) memset(d[i].data, v, d[i].bytes);
}

void RSilenceFillScaled(RBufDesc *d, uint32_t count, uint32_t flags, uint32_t frames, uint32_t frameSize)
{
    uint8_t v = (flags & 5) == 0 ? 0x80 : 0;
    uint32_t n = frames * frameSize;
    if (frames == 0) return;
    for (uint32_t i = 0; i < count; i++)
        if (n != 0 && d[i].data != NULL) memset(d[i].data, v, n);
}

char *RToLowerInPlace(char *s)
{
    for (char *p = s; *p != '\0'; p++)
        if (*p >= 'A' && *p <= 'Z') *p = (char)(*p + 32);
    return s;
}

int RFindBackslash(const char *s, int n)
{
    int i = 0;
    while (i < n && s[i] != '\\')
        i++;
    return i;
}

int RChainDepth36(const uint8_t *table, uint32_t idx)
{
    int n = 0;
    while (1 < idx + 1u) {
        n++;
        uint32_t next;
        memcpy(&next, table + 4 + (size_t)idx * 0x24, 4);
        idx = next;
    }
    return n;
}

uint8_t *RCopyBackward24(const uint8_t *first, const uint8_t *last, uint8_t *destEnd,
                         void (*copy)(uint8_t *dst, const uint8_t *src))
{
    for (long n = (long)((last - first) / 0x18); n > 0; n--) {
        last -= 0x18;
        destEnd -= 0x18;
        copy(destEnd, last);
    }
    return destEnd;
}

uint8_t *RAllocThenCopy(uint8_t *block, const uint8_t *b, const uint8_t *e, size_t stride)
{
    uint8_t *p = block;
    for (; b != e; b += stride) {
        if (p != NULL) memcpy(p, b, stride);
        p += stride;
    }
    return block;
}

void RSwapHeaderEntries(uint16_t *h, void (*entry)(uint16_t *e), int swapFirst)
{
    if (swapFirst) {
        h[1] = (uint16_t)(h[1] << 8 | h[1] >> 8);
        h[0] = (uint16_t)(h[0] << 8 | h[0] >> 8);
        for (uint16_t i = 0; i < h[1]; i++)
            entry(h + 2 + (size_t)i * 0xf);
    } else {
        uint16_t n = h[1];
        for (uint16_t i = 0; i < n; i++)
            entry(h + 2 + (size_t)i * 0xf);
        h[1] = (uint16_t)(n << 8 | n >> 8);
        h[0] = (uint16_t)(h[0] << 8 | h[0] >> 8);
    }
}

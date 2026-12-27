#include "RLeaf58.h"
#include <string.h>
#include <strings.h>

static uint32_t rd32(const uint8_t *o, size_t off)
{
    uint32_t v;
    memcpy(&v, o + off, 4);
    return v;
}

uint32_t RMemStreamWrite(RMemStream *s, const void *src, uint32_t n, int *errnoOut)
{
    if (n != 0) {
        if ((size_t)(s->cap - (size_t)(s->pos - s->begin)) < n) {
            *errnoOut = 0x1b;
            return 0xffffffffu;
        }
        memcpy(s->pos, src, n);
        s->pos += n;
    }
    return n;
}

uint32_t RMemStreamRead(RMemStream *s, void *dst, uint32_t n)
{
    if (n != 0) {
        long room = (long)s->cap - (long)(s->pos - s->begin);
        if (room < 1) {
            n = 0;
        } else {
            if (room < (long)n) n = (uint32_t)room;
            memcpy(dst, s->pos, n);
            s->pos += n;
        }
    }
    return n;
}

void RDropRef(uint32_t *count, void (*release)(void), void (*del)(void))
{
    uint32_t c = *count;
    *count = c - 1;
    if (c - 1 == 0) {
        if (release != NULL) release();
        del();
    }
}

int RStrcasecmpAt(const char *table, const char *pool, uint32_t poolSize, const uint16_t *beOffset)
{
    uint32_t off = (uint16_t)(*beOffset << 8 | *beOffset >> 8);
    if (off < poolSize) return strcasecmp(table, pool + off);
    return 0;
}

uint32_t RCompressBoundIf(uint32_t p, uint32_t n)
{
    if (p == 0) return 0;
    return n + (n >> 12) + (n >> 14) + (n >> 25) + 13;
}

uint32_t RIfStateTwoRun(const uint8_t *obj, void (*run)(void))
{
    if (rd32(obj, 0x188) != 2) return 0xffffd591u;
    run();
    return 0;
}

uint32_t RPropFlagSize(int sel, uint32_t *size, uint32_t *flag, uint32_t (*fallback)(void))
{
    if (sel == 0x1a) {
        *flag = 1;
    } else {
        if (sel != 0x1d) return fallback();
        *flag = 0;
    }
    *size = 4;
    return 0;
}

uint32_t RGuardedCall9(const uint32_t *obj, uint32_t arg, uint32_t (*call)(void))
{
    if (obj[0] != 0 && arg != 0) return call();
    return 9;
}

uint32_t RReadShortField(uint8_t *rec, uint32_t kind, int (*read)(uint16_t *v))
{
    if (kind == 2) return 5;
    uint16_t v = 0;
    if (read(&v) == 0) {
        memcpy(rec + 0x28, &v, 2);
        return 0;
    }
    return 2;
}

uint32_t RCallReturnFirst(uint32_t p, uint32_t q, void (*call)(uint32_t p, uint32_t q))
{
    call(p, q);
    return p;
}

uint32_t RCallOutWord(void (*call)(uint32_t *out))
{
    uint32_t v = 0;
    call(&v);
    return v;
}

uint16_t RCallOutShort(void (*call)(uint16_t *out))
{
    uint16_t v = 0;
    call(&v);
    return v;
}

void RCallWithProduct(const uint8_t *obj, void (*call)(const uint8_t *at, uint32_t v))
{
    call(obj + 0x34, rd32(obj, 4) * rd32(obj, 0x24));
}

void RCallWithField8(const uint8_t *obj, uint32_t a, uint32_t b,
                     void (*call)(const uint8_t *at, uint32_t w, uint32_t a, uint32_t b))
{
    call(obj + 4, rd32(obj, 8), a, b);
}

int RComposeCReturnZero(uint32_t a, uint32_t b, uint32_t c, uint32_t (*f)(uint32_t a, uint32_t b),
                        void (*g)(uint32_t v, uint32_t c))
{
    g(f(a, b), c);
    return 0;
}

int RCallPairReturnZero(uint32_t a, uint32_t b, void (*call)(uint32_t *pair))
{
    uint32_t p[2] = {a, b};
    call(p);
    return 0;
}

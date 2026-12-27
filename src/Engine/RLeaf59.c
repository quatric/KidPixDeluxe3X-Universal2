#include "RLeaf59.h"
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

uint32_t RPropSize4or8(int sel, uint32_t kind, uint32_t *size, uint32_t *flag, uint32_t (*fallback)(void))
{
    if (sel == 0x1a) {
        *size = 4;
    } else {
        if (sel != 64000) return fallback();
        if (kind != 1) return 0;
        *size = 8;
    }
    *flag = 1;
    return 0;
}

uint32_t RAddrOrFallback(uint32_t base, int sel, uint32_t (*fallback)(void))
{
    if (sel != 1) return fallback();
    return base + 0xf0;
}

void RCallWhen(int cond, void (*call)(void), void (*other)(void))
{
    if (cond)
        call();
    else if (other != NULL)
        other();
}

int RInRangeNotEmpty(const double *r, double v, int (*empty)(const double *r))
{
    return v <= r[1] && r[0] <= v && empty(r) == 0;
}

int RSetOrFlag10(uint32_t w, uint32_t flags)
{
    return (w != 0 || (flags & 0x10) != 0) ? 1 : 0;
}
int RStateTwoModeOne(const uint8_t *obj)
{
    return rd32(obj, 0x188) == 2 && rd32(obj, 0x1e0) == 1;
}

void RFillRemainder(uint32_t n, uint32_t (*produce)(void), void (*fill)(uint32_t u))
{
    uint32_t u = produce();
    if (u < n) fill(u);
}

void RDefaultThirdRun(const uint8_t *obj, uint32_t p2, uint32_t p3, uint32_t p4,
                      void (*run)(const uint8_t *obj, uint32_t p2, uint32_t p3, uint32_t p4, int one))
{
    if (p3 == 0) p3 = rd32(obj, 0x44);
    run(obj, p2, p3, p4, 1);
}

uint32_t RErrIfZeroShort(int16_t s)
{
    return s == 0 ? 0x29ccu : 0;
}

int RCallIfArgReturnZero(uint32_t h, uint32_t v, void (*call)(uint32_t h, uint32_t v))
{
    if (v != 0) call(h, v);
    return 0;
}

uint32_t RCallZeroReturnArg(uint32_t p, void (*call)(int z))
{
    call(0);
    return p;
}

const int16_t *RSkipHeader180(const int16_t *p)
{
    return *p == 0x180 ? p + 10 : p;
}
const int16_t *RIfKind4349(const int16_t *p)
{
    return *p == 0x4349 ? p : NULL;
}

uint32_t RGuardedAddCode(uint32_t handle, const uint32_t *p, uint32_t err, void (*add)(uint32_t h, uint32_t w))
{
    if (handle == 0 || *p == 0) return err;
    add(handle, *p);
    return 0;
}

void RSetFlag16cOnce(uint8_t *obj, void (*first)(void), void (*second)(void))
{
    if (obj[0x16c] == 0) {
        obj[0x16c] = 1;
        first();
        second();
    }
}

uint32_t RCountMinusOne16(uint32_t begin, uint32_t end)
{
    return (((int32_t)(end - begin)) >> 2) - 1u & 0xffffu;
}

uint32_t RClaimFlag24(uint8_t *obj, uint32_t self)
{
    if (rd16(obj, 0x24) == 0) {
        wr16(obj, 0x24, 1);
        return self;
    }
    return 0;
}

void RDecShort4(uint8_t *obj)
{
    int16_t v = rd16(obj, 4);
    if (v != 0) wr16(obj, 4, (int16_t)(v - 1));
}

uint32_t RLazyBuffer8(uint8_t *obj, uint32_t (*alloc)(uint32_t size))
{
    if (rd32(obj, 8) == 0 && rd32(obj, 0x14) == 0) wr32(obj, 8, alloc(rd32(obj, 0xc)));
    return rd32(obj, 8);
}

void RCallUnlessEnd(const uint8_t *obj, uint32_t (*find)(void), void (*call)(void))
{
    if (find() != rd32(obj, 8)) call();
}

int RFlaggedTwoCalls(uint32_t flags, uint32_t h, void (*first)(void), void (*second)(void))
{
    if ((flags & 1) != 0) {
        first();
        if (h != 0) second();
    }
    return 0;
}

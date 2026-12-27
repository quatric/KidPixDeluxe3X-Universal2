#include "RLeaf78.h"

static uint32_t vbase(const RGuest70 *g, uint32_t obj)
{
    return obj + g->rd32(g->rd32(obj) - 0xc);
}
static uint64_t rd64(const RGuest70 *g, uint32_t a)
{
    return (uint64_t)g->rd32(a) | ((uint64_t)g->rd32(a + 4) << 32);
}

void RFwdGlobalRest(uint32_t global, uint32_t rest, RCall8 call)
{
    call(global, rest, 0, 0, 0, 0, 0, 0);
}
uint64_t RFwdGlobalWide(const RGuest70 *g, uint32_t global, RCall8 call)
{
    return rd64(g, call(global, 0, 0, 0, 0, 0, 0, 0));
}
void RFwdFieldRest(uint32_t obj, uint32_t off, uint32_t rest, RCall8 call)
{
    call(obj + off, rest, 0, 0, 0, 0, 0, 0);
}
void RFwdTwiceRest(uint32_t p, uint32_t rest, RCall8 call)
{
    call(p, p, rest, 0, 0, 0, 0, 0);
}
void RFwdRestAfterKind(uint32_t p, uint32_t kind, uint32_t rest, RCall8 call)
{
    call(p, kind, rest, 0, 0, 0, 0, 0);
}

int RFwdIndexOf(const RGuest70 *g, uint32_t obj, uint32_t rest, RCall8 call)
{
    uint32_t i = call(g->rd32(obj + 0x50), g->rd32(obj + 0x54), rest, 0, 0, 0, 0, 0);
    return (int32_t)(i - g->rd32(obj + 0x50)) >> 2;
}

void RFwdSelfWord500(const RGuest70 *g, uint32_t obj, uint32_t item, RCall8 call)
{
    call(g->rd32(obj + 500), item, obj, 0, 0, 0, 0, 0);
}
void RFwdOwnerPair(const RGuest70 *g, uint32_t obj, RCall8 call)
{
    call(g->rd32(obj + 200), g->rd32(obj + 0xa0), g->rd32(obj + 0xa4), 0, 0, 0, 0, 0);
}
void RFwdPane268(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, RCall8 call)
{
    call(g->rd32(obj + 0x268), a, b, 1, 0, 0, 0, 0);
}
void RFwdPane268One(const RGuest70 *g, uint32_t obj, RCall8 call)
{
    call(g->rd32(obj + 0x268), 1, 0, 0, 0, 0, 0, 0);
}

int RFwdShort4(uint32_t a, uint32_t b, uint32_t c, uint32_t d, RCall8 call)
{
    return (int16_t)call(a, b, c, d, 0, 0, 0, 0);
}
int RFwdShortField74(uint32_t obj, int16_t s, RCall8 call)
{
    return (int16_t)call((uint32_t)(int32_t)s, obj + 0x74, 0, 0, 0, 0, 0, 0);
}
int RFwdShortConst(RCall8 call)
{
    return (int16_t)call(0xe10, 0xe11, 0, 0, 0, 0, 0, 0);
}
int RFwdShortFromLink(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e,
                      RCall8 call)
{
    return (int16_t)call(g->rd32(obj + 0x3c), a, b, c, d, e, 0, 0);
}

uint32_t RFwdReturnZero(uint32_t a, uint32_t b, RCall8 call)
{
    call(a, b, 0, 0, 0, 0, 0, 0);
    return 0;
}
uint32_t RFwdConstZero(RCall8 call)
{
    call(0x2a73, 0, 0, 0, 0, 0, 0, 0);
    return 0;
}
void RFwdField0xe4(uint32_t obj, int16_t s, RCall8 call)
{
    call(obj + 0xe4, (uint32_t)(int32_t)s, 0, 0, 0, 0, 0, 0);
}

double RFwdScaled255(const RGuest70 *g, uint32_t obj, RCall8 call)
{
    uint32_t r = call(1, (uint32_t)(g->rd16(obj + 0x188) + 1), 0, 0, 0, 0, 0, 0);
    return (double)((float)(int32_t)r * 255.0f);
}

uint64_t RFwdWideAt(const RGuest70 *g, uint32_t obj, RCall8 call)
{
    uint32_t i = call(0, 7, 0, 0, 0, 0, 0, 0);
    return rd64(g, obj + 0x1c + i * 8);
}

void RFwdWithGlobal(const RGuest70 *g, uint32_t obj, int16_t s2, int16_t s3, uint32_t global, RCall8 call)
{
    call((uint32_t)(int32_t)s2, (uint32_t)(int32_t)s3, g->rd32(obj + 0x110), global, 8, 0, 0, 0);
}

void RFwdRecordFields(const RGuest70 *g, uint32_t p1, uint32_t rec, uint32_t a, uint32_t b, RCall8 call)
{
    call(p1, rec, g->rd32(rec + 0x14), g->rd32(rec + 0x18), g->rd32(rec + 0x10), (uint32_t)(int32_t)g->rd16(rec + 8), a,
         b);
}

uint32_t RFwdDerefZero(const RGuest70 *g, uint32_t p, RCall8 call)
{
    call(g->rd32(p), 0, 0, 0, 0, 0, 0, 0);
    return 0;
}
uint32_t RFwdWord50(const RGuest70 *g, uint32_t p, RCall8 call)
{
    return g->rd32(call(p, 0, 0, 0, 0, 0, 0, 0) + 0x50);
}
uint64_t RFwdWide34(const RGuest70 *g, uint32_t p, RCall8 call)
{
    return rd64(g, call(p, 0, 0, 0, 0, 0, 0, 0) + 0x34);
}

uint32_t RFwdOrFlag(uint32_t value, uint32_t flag)
{
    return value | flag;
}
void RFwdVirtualBaseArgs(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e,
                         RCall8 call)
{
    call(vbase(g, obj), a, b, c, d, e, 0, 0);
}

uint32_t RFwdRoundUp512(const RGuest70 *g, uint32_t obj, RCall8 call)
{
    uint64_t w = rd64(g, vbase(g, obj) + 100);
    uint32_t r = call(0, 0x402e0000, (uint32_t)w, (uint32_t)(w >> 32), 0, 0, 0, 0);
    return (r + 0x1ffu) & 0xfffffe00u;
}

void RFwdPaneVolume(const RGuest70 *g, uint32_t obj, uint32_t v, RCall8 call)
{
    call(g->rd32(obj + 0x14), 0, 0, 0, v, 0, 0, 0);
}
void RFwdTailArgs(const RGuest70 *g, uint32_t obj, RCall8 call)
{
    call(obj + 0xc, g->rd32(obj + 8) + 0x6c, g->rd32(obj + 4), 0, 0, 0, 0, 0);
}
void RFwdPairWords(const RGuest70 *g, uint32_t p, RCall8 call)
{
    call(p, g->rd32(p), g->rd32(p + 4), 0, 0, 0, 0, 0);
}
void RFwdFirstWord(const RGuest70 *g, uint32_t p, RCall8 call)
{
    call(p, g->rd32(p), 0, 0, 0, 0, 0, 0);
}
void RFwdRecWord4(const RGuest70 *g, uint32_t a, uint32_t rec, uint32_t b, uint32_t c, RCall8 call)
{
    call(a, g->rd32(rec + 4), b, c, rec, 0, 0, 0);
}
void RFwdRecWords8c(const RGuest70 *g, uint32_t a, uint32_t rec, RCall8 call)
{
    call(a, rec, g->rd32(rec + 8), g->rd32(rec + 0xc), 0, 0, 0, 0);
}
void RFwdRecWord8(const RGuest70 *g, uint32_t a, uint32_t rec, uint32_t b, uint32_t c, RCall8 call)
{
    call(a, rec, g->rd32(rec + 8), b, c, 0, 0, 0);
}
void RFwdWithWord58(const RGuest70 *g, uint32_t obj, uint32_t rec, RCall8 call)
{
    call(obj, rec, g->rd32(obj + 0x58), 0, 0, 0, 0, 0);
}
void RFwdRecReorder(const RGuest70 *g, uint32_t a, uint32_t rec, RCall8 call)
{
    call(a, g->rd32(rec + 8), 1, 0, g->rd32(rec), g->rd32(rec + 4), 0, 0);
}
uint32_t RFwdReturnFirst(uint32_t a, uint32_t b, RCall8 call)
{
    call(a, b, 0, 0, 0, 0, 0, 0);
    return a;
}

void RFwdPairFromObj(const RGuest70 *g, uint32_t obj, uint32_t rec, RCall8 call)
{
    uint32_t p = g->rd32(obj + 0x14);
    call(g->rd32(rec + 8), rec, (uint32_t)(int32_t)g->rd16(p), p + 2, 0, 0, 0, 0);
}

uint32_t RFwdWordFromObj(const RGuest70 *g, uint32_t obj, uint32_t rec, RCall8 call)
{
    call(g->rd32(rec + 8), rec, g->rd32(obj + 0x14), 0, 0, 0, 0, 0);
    return 0;
}

void RFwdStaticDtor(uint32_t addr, uint32_t value, RCall8 call)
{
    call(addr, value, 0, 0, 0, 0, 0, 0);
}

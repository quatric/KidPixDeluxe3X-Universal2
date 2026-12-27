#include "RLeaf84.h"
#include <string.h>

static uint64_t q(const RGuest70 *g, uint32_t a)
{
    return (uint64_t)g->rd32(a) | (uint64_t)g->rd32(a + 4) << 32;
}
static float fl(const RGuest70 *g, uint32_t a)
{
    uint32_t w = g->rd32(a);
    float f;
    memcpy(&f, &w, 4);
    return f;
}

int16_t RSecondShort(uint32_t a, int16_t b)
{
    (void)a;
    return b;
}
uint64_t RQword10(const RGuest70 *g, uint32_t p)
{
    return q(g, p + 0x10);
}
uint64_t RQwordAt(const RGuest70 *g, uint32_t global)
{
    return q(g, global);
}
int RShortAt(const RGuest70 *g, uint32_t global)
{
    return g->rd16(global);
}
double RShort628(const RGuest70 *g, uint32_t obj)
{
    return (double)g->rd16(obj + 0x628);
}
double RPercent5c4(const RGuest70 *g, uint32_t obj)
{
    return (double)((float)g->rd16(obj + 0x5c4) / 100.0);
}
double RPercent5c6(const RGuest70 *g, uint32_t obj)
{
    return (double)((float)g->rd16(obj + 0x5c6) / 100.0);
}
int32_t RThirdsTimes(const RGuest70 *g, uint32_t obj, int32_t k)
{
    int32_t d = (int32_t)(g->rd32(obj + 8) - g->rd32(obj + 4)) >> 2;
    return (int32_t)((uint32_t)d * 0xaaaaaaabu * (uint32_t)k);
}
uint32_t RWordAt(const RGuest70 *g, uint32_t p)
{
    return g->rd32(p);
}
double RConst112(void)
{
    return 112.0;
}
double RZero(void)
{
    return 0;
}
double RFloat4(const RGuest70 *g, uint32_t p)
{
    return (double)fl(g, p + 4);
}
double RDouble1c(const RGuest70 *g, uint32_t p)
{
    uint64_t v = q(g, p + 0x1c);
    double d;
    memcpy(&d, &v, 8);
    return d;
}
double RFloatOwner60(const RGuest70 *g, uint32_t obj)
{
    return (double)fl(g, g->rd32(obj + 0x11c) + 0x60);
}
double RCube(float x)
{
    return (double)(x * x * x);
}
static double dbl(const RGuest70 *g, uint32_t a)
{
    uint64_t v = q(g, a);
    double d;
    memcpy(&d, &v, 8);
    return d;
}
double RSpan(const RGuest70 *g, uint32_t p)
{
    return dbl(g, p + 8) - dbl(g, p);
}
int RULessEq(const RGuest70 *g, uint32_t a, uint32_t b)
{
    return g->rd32(b) <= g->rd32(a);
}
double RFixedToReal(int32_t v)
{
    return (double)((float)v * 1.5258789e-05);
}
uint32_t RLastIndex(const RGuest70 *g, uint32_t global)
{
    return (uint32_t)(((int32_t)(g->rd32(global + 8) - g->rd32(global + 4)) >> 2) - 1) & 0xffff;
}
uint32_t RForwardSlot98(const RGuest70 *g, uint32_t obj, int16_t s, uint32_t c, RVcall75 vc)
{
    vc(g->rd32(obj + 0x54), 0x98, (uint32_t)(uint16_t)s, c, 0, 0, 0);
    return 1;
}
void RSlot74WithWord(const RGuest70 *g, uint32_t obj, RVcall75 vc)
{
    vc(obj, 0x74, g->rd32(obj + 0x3a0), 0, 0, 0, 0);
}

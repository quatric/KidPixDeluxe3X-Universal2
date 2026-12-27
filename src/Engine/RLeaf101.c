#include "RLeaf101.h"

#define C0(f)          (f)(0, 0, 0, 0, 0, 0, 0, 0)
#define C1(f, a)       (f)((a), 0, 0, 0, 0, 0, 0, 0)
#define C2(f, a, b)    (f)((a), (b), 0, 0, 0, 0, 0, 0)
#define C3(f, a, b, c) (f)((a), (b), (c), 0, 0, 0, 0, 0)
#define V0(vc, s, sl)  (vc)((s), (sl), 0, 0, 0, 0, 0)

void RInitDerived(const RGuest70 *g, uint32_t p, uint32_t vt, RCall8 base)
{
    C1(base, p);
    g->wr32(p + 0x58, 0);
    g->wr32(p, vt + 8);
    g->wr32(p + 0x5c, 0);
    g->wr32(p + 0x60, 0);
}
void RInitDerivedArgs(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t vt, RCall8 base, RCall8 ext)
{
    C3(base, p, b, 0);
    g->wr32(p + 0x58, 0);
    g->wr32(p, vt + 8);
    g->wr32(p + 0x5c, 0);
    g->wr32(p + 0x60, 0);
    C3(ext, p, b, c);
}
uint32_t RFetchCallbackResult(const RGuest70 *g, uint32_t p, uint32_t cbAddr, uint32_t argAddr, RCall8 ic)
{
    uint32_t cb = g->rd32(cbAddr);
    if (cb != 0) g->wr32(p, C2(ic, cb, g->rd32(argAddr)));
    return cb == 0;
}
void RDtorSlot4(const RGuest70 *g, uint32_t p, uint32_t vt, uint32_t off, RCall8 tail, RVcall75 vc)
{
    g->wr32(p, vt);
    uint32_t q = g->rd32(p + off);
    if (q != 0) V0(vc, q, 4);
    C0(tail);
}
void RPushNode(const RGuest70 *g, uint32_t head, uint32_t node)
{
    g->wr32(node, g->rd32(head));
    g->wr32(head, node);
}
void RInitFloatDefaults(const RGuest70 *g, uint32_t p, uint32_t vt)
{
    g->wr32(p + 0xc, 3);
    g->wr32(p + 0x10, 3);
    g->wr32(p + 0x18, 0);
    g->wr32(p + 4, 0x3f000000);
    g->wr32(p + 0x1c, 0);
    g->wr32(p + 8, 0x3f800000);
    g->wr32(p, vt + 8);
}
void RInitStringBuf(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t vt, RCall8 f)
{
    for (uint32_t o = 0; o <= 0x10; o += 4)
        g->wr32(p + o, 0);
    g->wr32(p + 0x14, vt + 0xc);
    if (b != 0) C2(f, p, b);
}
void RInitZeroBuffer(const RGuest70 *g, uint32_t p, uint32_t n, RCall8 f, RCall8 memsetf)
{
    uint32_t pv = C1(f, n);
    g->wr32(p + 4, pv);
    g->wr32(p, 0x355b28);
    if (pv != 0) C3(memsetf, pv, 0, n);
}
void RDtorBuffer(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 tail)
{
    g->wr32(p, 0x355ae8);
    if (g->rd32(p + 8) != 0) {
        C1(f, g->rd32(p + 4));
        g->wr32(p + 8, 0);
    }
    if (g->rd32(p + 4) != 0) C1(gg, g->rd32(p + 4));
    g->wr32(p + 4, 0);
    C0(tail);
}
void RDtorPair(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 tail)
{
    g->wr32(p, 0x34b9a8);
    C2(f, p, 1);
    C2(gg, p, 0);
    if (g->rd32(p + 0x48) != 0) {
        C1(h, g->rd32(p + 0x48));
        g->wr32(p + 0x48, 0);
    }
    C1(k, p);
    C0(tail);
}
void RDtorOwner(const RGuest70 *g, uint32_t p, RCall8 h, RCall8 k, RCall8 tail, RVcall75 vc)
{
    g->wr32(p, 0x34b928);
    uint32_t q = g->rd32(p + 0x3c);
    if (q != 0) V0(vc, q, 4);
    if (g->rd32(p + 0x40) != 0) C1(h, g->rd32(p + 0x40));
    C1(k, p);
    C0(tail);
}
void RInitHeader(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t v)
{
    g->wr32(p, b);
    g->wr8(p + 4, 0);
    g->wr32(p + 8, 0);
    g->wr32(p + 0xc, 0);
    g->wr32(p + 0x10, v);
    for (uint32_t o = 0x14; o <= 0x24; o += 4)
        g->wr32(p + o, 0);
}
void RInitWindow(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t vt, RCall8 base)
{
    C2(base, p, b);
    g->wr32(p, vt + 8);
    g->wr32(p + 0xf0, vt + 0xe4);
    g->wr32(p + 0x118, 0);
    g->wr32(p + 0x11c, 0);
    g->wr32(p + 0x120, 0);
}
void RInitRing(const RGuest70 *g, uint32_t p, uint32_t vt)
{
    g->wr32(p, vt + 0xc);
    g->wr32(p + 4, vt + 0xc);
    g->wr32(p + 8, 0);
    g->wr32(p + 0xc, 0);
    g->wr32(p + 0x10, 0);
    g->wr16(p + 0x14, 0);
    g->wr32(p + 0x18, 0);
    g->wr32(p + 0x1c, 0);
    g->wr32(p + 0x20, 0);
}
void RInitNode(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f)
{
    g->wr16(p + 4, b);
    g->wr32(p + 8, 0);
    g->wr32(p + 0xc, 0);
    g->wr32(p + 0x10, 0);
    g->wr32(p, 0x363cf8);
    C1(f, p + 0x1c);
    g->wr32(p + 0x14, 0);
    g->wr32(p + 0x18, 0);
    g->wr16(p + 0x2c, 0);
}
void RDtorLists101(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 tail)
{
    g->wr32(p, 0x355a10);
    C2(f, p + 4, 1);
    C2(gg, p, 0);
    if (g->rd32(p + 8) != 0) C1(h, g->rd32(p + 8));
    if (g->rd32(p + 0xc) != 0) C1(h, g->rd32(p + 0xc));
    C1(k, p + 4);
    C0(tail);
}
uint32_t RSystemVersion(const RGuest70 *g, uint32_t p, uint32_t a, RCall8 gest)
{
    if (g->rd32(a) == 0) {
        C2(gest, 0x73797331, a);
        C2(gest, 0x73797332, a + 4);
        C2(gest, 0x73797333, a + 8);
    }
    g->wr32(p, g->rd32(a));
    g->wr32(p + 4, g->rd32(a + 4));
    g->wr32(p + 8, g->rd32(a + 8));
    return p;
}
void RStoreSigned64(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 tail, RVcall75 vc)
{
    if ((uint8_t)V0(vc, p, 0x18) != 0 && q != 0) {
        uint32_t v = C1(f, p + 4);
        g->wr32(q, v);
        g->wr32(q + 4, (uint32_t)((int32_t)v >> 31));
    }
    C0(tail);
}
void RGuardedCall(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc)
{
    (void)g;
    uint8_t c = (uint8_t)V0(vc, p + 0x4c, 8);
    C1(f, p);
    if (c != 0) V0(vc, p + 0x4c, 0xc);
}
uint32_t RCastedField(const RGuest70 *g, uint32_t p, RCall8 dyn)
{
    uint32_t o = g->rd32(p + 0xb4);
    if (o != 0) {
        uint32_t i = C1(dyn, o);
        if (i != 0 && g->rd32(i + 0x80) != 0) return g->rd32(g->rd32(i + 0x80) + 0x80);
    }
    return 0;
}
void RToggleActive(const RGuest70 *g, uint32_t global, uint32_t g2, uint16_t v, RCall8 f, RCall8 dyn, RCall8 h)
{
    uint32_t i = C1(f, global);
    uint32_t r = 0;
    if (i != 0) r = C1(dyn, i);
    C1(h, g->rd32(r + 0x80));
    g->wr16(g->rd32(g2) + 0x4c, (int16_t)v);
}

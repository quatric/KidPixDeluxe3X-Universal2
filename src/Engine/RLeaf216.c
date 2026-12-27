#include "RLeaf216.h"

static int16_t lo(uint32_t v)
{
    return (int16_t)v;
}
static int16_t hi(uint32_t v)
{
    return (int16_t)(v >> 16);
}
static uint32_t pk(int16_t l, int16_t h)
{
    return (uint32_t)(uint16_t)l | ((uint32_t)(uint16_t)h << 16);
}

void RLayoutSlotItems(const RGuest70 *g, uint32_t self, uint32_t slots, int16_t count, int16_t first,
                      uint32_t pointScratch, uint32_t rectScratch, RCall8 recOf, RCall8 move, RCall8 setBounds)
{
    uint32_t p = slots - (uint32_t)((int32_t)first * 8);
    uint32_t n = (uint32_t)((int32_t)(g->rd32(self + 0x24c) - g->rd32(self + 0x248)) >> 2);
    for (uint32_t i = 0; i < n; i++, p += 8) {
        uint32_t item = g->rd32(g->rd32(self + 0x248) + i * 4);
        uint32_t sub = g->rd32(item + 0x98);
        uint32_t rec = recOf(item, 0, 0, 0, 0, 0, 0, 0);
        uint32_t pos = g->rd32(item + 0xa8);
        uint32_t tl = g->rd32(item + 0xa0), br = g->rd32(item + 0xa4);
        int16_t dx, dy;
        uint32_t ntl;
        if ((int16_t)i < first || (int32_t)first + count <= (int32_t)i) {
            dx = (int16_t)-lo(tl);
            dy = (int16_t)-hi(tl);
            ntl = 0;
            g->wr16(rec + 0x20c, (int16_t)0xffff);
            g->wr16(rec + 0x216, 0);
            g->wr16(sub + 0xca, (int16_t)0xffff);
            g->wr16(sub + 0xdc, (int16_t)0xffff);
        } else {
            ntl = g->rd32(p);
            dx = (int16_t)((int16_t)g->rd16(p) - lo(tl));
            dy = (int16_t)((int16_t)g->rd16(p + 2) - hi(tl));
            g->wr16(rec + 0x20c, (int16_t)((int16_t)i - first));
            g->wr16(rec + 0x216, 1);
            g->wr16(sub + 0xca, 0x97);
            g->wr16(sub + 0xdc, 0x97);
        }
        int16_t bx = (int16_t)((lo(br) + lo(ntl)) - lo(tl));
        int16_t by = (int16_t)((hi(ntl) + hi(br)) - hi(tl));
        int16_t px = (int16_t)(dx + lo(pos));
        int16_t py = (int16_t)(dy + hi(pos));
        uint32_t nbr = pk(bx, by);
        if (px != lo(pos) || py != hi(pos) || lo(ntl) != lo(tl) || bx != lo(br) || hi(ntl) != hi(tl) || by != hi(br)) {
            g->wr32(pointScratch, pk(px, py));
            g->wr32(rectScratch, ntl);
            g->wr32(rectScratch + 4, nbr);
            move(item, pointScratch, 0, 0, 0, 0, 0, 0);
            setBounds(item, rectScratch, 0, 0, 0, 0, 0, 0);
        }
    }
}

static void putPair(const RGuest70 *g, uint32_t at, uint64_t v)
{
    g->wr32(at, (uint32_t)v);
    g->wr32(at + 4, (uint32_t)(v >> 32));
}

uint32_t RClassifyMediaObject(const RGuest70 *g, uint32_t owner, uint32_t obj, uint32_t outPair, RVcall75 vc,
                              uint64_t (*durationOf)(uint32_t handle), uint64_t (*movieSize)(uint32_t handle))
{
    if (obj == 0) return 0;
    uint32_t type = g->rd32(obj + 8);
    uint32_t u, textFlag = 0, movie = 0;
    if (type == 0x74535741 || type == 0x74535746 || type == 0x74334441) {
        if ((int16_t)vc(owner, 0, obj, 0, 0, 0, 0) == 0) return 0;
        if (outPair != 0) putPair(g, outPair, durationOf(vc(obj, 0x1c, 0, 0, 0, 0, 0)));
        u = vc(obj, 0x48, 0, 0, 0, 0, 0);
        textFlag = u & 1;
    } else if (type == 0x74545854) {
        if ((int16_t)vc(owner, 0, obj, 0, 0, 0, 0) == 0) return 0;
        uint32_t w = g->rd32(obj + 0x48);
        if (w == 0) return 0;
        if (outPair != 0) {
            g->wr32(outPair, g->rd32(w + 0xfa68));
            g->wr32(outPair + 4, g->rd32(w + 0xfa6c));
        }
        u = vc(obj, 0x48, 0, 0, 0, 0, 0);
        textFlag = (int16_t)g->rd16(w + 0xfa48) != 0;
    } else if (type == 0x744d4f56) {
        if ((int16_t)vc(owner, 0, obj, 0, 0, 0, 0) == 0) return 0;
        if (outPair != 0) putPair(g, outPair, movieSize(g->rd32(obj + 0x40)));
        u = vc(obj, 0x48, 0, 0, 0, 0, 0);
        movie = 1;
    } else {
        return 0;
    }
    return ((movie | textFlag) & 1) << 2 | (u & 1) << 1 | 1;
}

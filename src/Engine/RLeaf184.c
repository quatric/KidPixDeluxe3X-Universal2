#include "RLeaf184.h"
#include <string.h>

uint32_t RCompositeChunkFor(const RGuest70 *g, uint32_t self, uint32_t identifier, RMsg113 msg, RCallPair151 typeOf,
                            RCall8 chunkOfType)
{
    uint32_t iv = msg(identifier, "intValue", 0, 0);
    if ((int16_t)iv == 0) return 0;
    uint32_t lock = g->rd32(self + 24), comps = g->rd32(self + 16);
    msg(lock, "lock", 0, 0);
    uint32_t id = iv & 0xffff;
    uint32_t chunk = msg(comps, "chunkForIdentifier:", id, 0);
    uint32_t loading = g->rd32(self + 32);
    if (chunk == 0 && loading != 0) {
        uint64_t t = typeOf(comps, 0, 0, 0);
        chunk = chunkOfType(loading, (uint32_t)t, (uint32_t)(t >> 32), identifier, 0, 0, 0, 0);
        if (chunk != 0 && (uint8_t)msg(chunk, "isComposite", 0, 0) != 0)
            msg(comps, "setChunk:forIdentifier:", chunk, id);
    }
    msg(lock, "unlock", 0, 0);
    return chunk;
}

void RSwapWindowState(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 getObj, RCall8 cast, RCall8 getInst,
                      RCall8 lookup, RCall8 enter, RCall8 layout, RCall8 leave, RVcall75 vcall)
{
    uint32_t obj = getObj(0, 0, 0, 0, 0, 0, 0, 0);
    uint32_t owner = obj != 0 ? cast(obj, 0, 0, 0, 0, 0, 0, 0) : 0;
    g->wr32(scratch, 0);
    if (g->rd32(p + 8) == 0 || (int16_t)g->rd16(p + 0xc) == 0) return;
    uint32_t inst = getInst(0, 0, 0, 0, 0, 0, 0, 0);
    lookup(g->rd32(inst + 8), g->rd32(p + 8), (uint32_t)(int32_t)(int16_t)g->rd16(p + 0xc), scratch, 0, 0, 0, 0);
    uint32_t w = g->rd32(scratch);
    if (w == 0) return;
    enter(owner, 0, 0, 0, 0, 0, 0, 0);
    uint16_t s = (uint16_t)vcall(w, 0x30, 0, 0, 0, 0, 0);
    g->wr16(w + 0x3a, 1);
    uint32_t a = g->rd32(w + 0x20), b = g->rd32(w + 0x24);
    layout(w, g->rd32(p + 0xe), g->rd32(p + 0x12), 0, 0, 0, 0, 0);
    g->wr32(p + 0xe, a);
    g->wr32(p + 0x12, b);
    vcall(w, 0x2c, (uint32_t)(int32_t)(int16_t)g->rd16(p + 0x16), 0, 0, 0, 0);
    g->wr16(p + 0x16, (int16_t)s);
    g->wr16(w + 0x3a, 0);
    leave(owner, 0, 0, 0, 0, 0, 0, 0);
}

void RSetClampedPosition(const RGuest70 *g, uint32_t p, double pos, RVcall75 vcall, RPosTry184 tryPos,
                         RPosSet184 setPos, RCall8 finish)
{
    (void)g;
    uint32_t lock = p + 0x16c;
    uint8_t held = (uint8_t)vcall(lock, 8, 0, 0, 0, 0, 0);
    if ((uint8_t)tryPos(p, pos, 1) == 0) {
        double d = pos;
        if (d >= 4294967295.0) d = 4294967295.0;
        if (d <= 0.0) d = 0.0;
        uint32_t u = (uint32_t)d & 0xfffffff0u;
        setPos(p, (double)u);
    }
    finish(p, 0, 0, 0, 0, 0, 0, 0);
    if (held) vcall(lock, 0xc, 0, 0, 0, 0, 0);
}

void RFillAudioFormat(const RGuest70 *g, uint32_t header, uint32_t bits, uint32_t out, int16_t flag)
{
    for (uint32_t i = 0; i < 40; i += 4)
        g->wr32(out + i, 0);
    uint32_t fmt = g->rd16(header) & 0xffff, ch = g->rd16(header + 2) & 0xffff, rate = g->rd32(header + 4);
    if (fmt == 1) {
        g->wr32(out + 8, 0x6c70636d);
        if (bits > 8) g->wr32(out + 0xc, 4);
    } else {
        g->wr32(out + 8, fmt);
    }
    if (flag != 0) g->wr32(out + 0xc, g->rd32(out + 0xc) | 2);
    double d = (double)rate;
    uint32_t w[2];
    memcpy(w, &d, 8);
    g->wr32(out, w[0]);
    g->wr32(out + 4, w[1]);
    g->wr32(out + 0x1c, ch);
    g->wr32(out + 0x20, bits);
    uint32_t n = (bits >> 3) * ch;
    g->wr32(out + 0x18, n);
    g->wr32(out + 0x14, 1);
    g->wr32(out + 0x10, n);
}

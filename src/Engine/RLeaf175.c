#include "RLeaf175.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

uint32_t RWritePackedTable(const RGuest70 *g, uint32_t p, uint32_t tbl, int16_t wide, uint32_t scratch, RCall8 emit,
                           RCall8 pack)
{
    uint32_t start = g->rd32(p + 8);
    uint32_t step = wide == 0 ? 2 : 4;
    uint32_t count = g->rd16(tbl);
    g->wr32(p + 8, count * step + start);
    g->wr32(p + 0xc, 0);
    for (uint32_t i = 0; i < count; i++) {
        uint32_t end = g->rd32(p + 8);
        uint32_t item = tbl + g->rd32(tbl + 4 + i * 4);
        uint8_t len = rb(g, item);
        g->wr8(scratch, len);
        if (emit(p, 1, scratch, 0, 0, 0, 0, 0) != 0) return g->rd32(p + 4);
        if (pack(p, item + 1, len >> 4, len & 0xf, 0, 0, 0, 0) != 0) return g->rd32(p + 4);
        uint32_t bits = g->rd32(p + 8) * 8 + g->rd32(p + 0xc);
        if ((bits & 7) != 0) bits = bits + 8 - (bits & 7);
        g->wr32(p + 8, i * step + start);
        g->wr32(p + 0xc, 0);
        uint32_t size;
        if (wide == 0) {
            g->wr16(scratch, (int16_t)((int16_t)end - (int16_t)start));
            size = 2;
        } else {
            g->wr32(scratch, end - start);
            size = 4;
        }
        uint32_t rc = emit(p, size, scratch, 0, 0, 0, 0, 0);
        if (rc != 0) return g->rd32(p + 4);
        g->wr32(p + 8, bits >> 3);
        g->wr32(p + 0xc, 0);
    }
    g->wr32(p + 4, 0);
    return 0;
}

uint32_t RInitRegistryParser(const RGuest70 *g, uint32_t self, uint32_t url, uint32_t builder, RMsg113 msg)
{
    uint32_t me = msg(self, "super init", 0, 0);
    if (me == 0) return 0;
    if ((uint8_t)msg(1, "validateReadingURL:", url, 0) != 0) {
        uint32_t cont = msg(msg(1, "alloc", 0, 0), "initWithReadingURL:", url, 0);
        g->wr32(me + 0x18, cont);
        if (cont != 0) {
            uint32_t res = msg(2, "new", 0, 0);
            g->wr32(me + 0x1c, res);
            if (msg(res, "loadFromContainer:chunksProcessor:", g->rd32(me + 0x18), 0) == 0) {
                uint32_t chunk = msg(g->rd32(me + 0x1c), "registryChunk", 0, 0);
                uint32_t data = msg(chunk, "data", 0, 0);
                uint32_t parser = msg(msg(3, "alloc", 0, 0), "initWithData:", data, 0);
                g->wr32(me + 0x20, parser);
                if (parser != 0) {
                    msg(parser, "setDelegate:", me, 0);
                    msg(me, "reset", 0, 0);
                    g->wr32(me + 0x14, msg(url, "copy", 0, 0));
                    g->wr32(me + 0x34, builder);
                    return me;
                }
            }
        }
    }
    msg(me, "release", 0, 0);
    return 0;
}

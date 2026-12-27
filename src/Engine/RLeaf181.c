#include "RLeaf181.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

void RDispatchChunkKind(const RGuest70 *g, uint32_t p1, uint32_t p2, RVcall75 vcall, RCall8 fallback)
{
    uint32_t kind = g->rd32(p2 + 8);
    if (kind == 0x73636874 || kind == 0xf3636874) {
        vcall(g->rd32(p1 + 0x74), 8, p1, p2, 0, 0, 0);
    } else if (kind - 0x44ee < 2) {
        if ((int16_t)g->rd16(p1 + 0xb4) != 0x4653) return;
        vcall(g->rd32(p1 + 0xac), 0x24, p1, p2, 0, 0, 0);
    } else {
        fallback(p1, p2, 0, 0, 0, 0, 0, 0);
    }
}

uint32_t RRefreshCachedString(const RGuest70 *g, uint32_t p1, uint32_t stream, uint32_t cache, uint32_t buf,
                              uint32_t scratch, RCall8 cast, RCall8 read, RVcall75 vcall)
{
    uint32_t o = cast(stream, 0, 0, 0, 0, 0, 0, 0);
    int fetch = o != 0 && g->rd32(o + 8) >= 4 && g->rd32(o + 8) < 0x15;
    if (!fetch && rb(g, cache) != 0) return 0;
    if (o == 0) return 0;
    g->wr32(o + 4, g->rd32(o + 4) + 1);
    g->wr32(scratch, o);
    read(p1, scratch, buf, 0, 0, 0, 0, 0);
    uint32_t refs = g->rd32(o + 4) - 1;
    g->wr32(o + 4, refs);
    if (refs == 0) vcall(o, 4, 0, 0, 0, 0, 0);
    uint32_t i = 0;
    while (rb(g, cache + i) == rb(g, buf + i) && rb(g, buf + i) != 0)
        i++;
    if (rb(g, cache + i) == rb(g, buf + i)) return 0;
    for (i = 0;; i++) {
        g->wr8(cache + i, rb(g, buf + i));
        if (rb(g, buf + i) == 0) break;
    }
    return 1;
}

void RDrawFrameItem(const RGuest70 *g, uint32_t self, uint32_t scratch, uint32_t zeroRect, RMsg113 msg,
                    RCall8 drawImage, RCall8 inset, RCall8 drawIn)
{
    if (g->rd32(self + 44) == 0) return;
    msg(self, "createCachedPreviewImageIfNeeded", 0, 0);
    uint32_t cached = g->rd32(self + 48);
    if (cached == 0) return;
    uint32_t port = msg(msg(0, "currentContext", 0, 0), "graphicsPort", 0, 0);
    uint32_t x = g->rd32(self + 28), y = g->rd32(self + 32), w = g->rd32(self + 36), h = g->rd32(self + 40);
    drawImage(port, x, y, w, h, cached, 0, 0);
    if (rb(g, self + 68) != 0) {
        inset(scratch, x, y, w, h, 0xc0800000, 0xc0800000, 0);
        uint32_t img = msg(0, "imageNamed:", 0, 0);
        drawIn(img, scratch, zeroRect, 2, 0x3f800000, 0, 0, 0);
    }
}

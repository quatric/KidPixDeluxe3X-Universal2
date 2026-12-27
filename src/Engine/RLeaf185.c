#include "RLeaf185.h"
#include <string.h>

static float bitsf(uint32_t u)
{
    float f;
    memcpy(&f, &u, 4);
    return f;
}
static uint32_t fbits(float f)
{
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}

void RDeleteFolderTree(const RGuest70 *g, uint32_t ctx, uint32_t errOff, uint32_t countOff, uint32_t flagOff,
                       uint32_t scratch, RCall8 open, RCall8 bulk, RCall8 setInfo, RCall8 del, RCall8 close)
{
    uint16_t e = (uint16_t)open(scratch, 0, 0, 0, 0, 0, 0, 0);
    g->wr16(ctx + errOff, (int16_t)e);
    if (e != 0) return;
    uint32_t iter = g->rd32(scratch);
    for (;;) {
        do {
            e = (uint16_t)bulk(iter, ctx, 0, 0, 0, 0, 0, 0);
            g->wr16(ctx + errOff, (int16_t)e);
            if (e != 0) goto done;
        } while (g->rd32(ctx + countOff) != 1);
        uint16_t flags = g->rd16(ctx + flagOff);
        if ((flags & 0x10) != 0) {
            RDeleteFolderTree(g, ctx, errOff, countOff, flagOff, scratch + 4, open, bulk, setInfo, del, close);
            if (g->rd16(ctx + errOff) != 0) {
                e = (uint16_t)g->rd16(ctx + errOff);
                goto done;
            }
        }
        if ((flags & 1) != 0) {
            g->wr16(ctx + flagOff, (int16_t)(flags & 0xfffe));
            setInfo(ctx, 0, 0, 0, 0, 0, 0, 0);
        }
        e = (uint16_t)del(ctx, 0, 0, 0, 0, 0, 0, 0);
        g->wr16(ctx + errOff, (int16_t)e);
        if (e != 0) break;
    }
done:
    if (e == 0xfa77) g->wr16(ctx + errOff, 0);
    close(iter, 0, 0, 0, 0, 0, 0, 0);
}

uint32_t RDequeCopy16(const RGuest70 *g, uint32_t out, uint32_t src, uint32_t srcBufEnd, uint32_t srcNode,
                      uint32_t srcEnd, uint32_t destIt)
{
    for (uint32_t i = 0; i < 16; i += 4)
        g->wr32(out + i, g->rd32(destIt + i));
    while (src != srcEnd) {
        uint32_t cur = g->rd32(out), kept = 0;
        if (cur != 0) {
            for (uint32_t i = 0; i < 16; i += 4)
                g->wr32(cur + i, g->rd32(src + i));
            kept = g->rd32(out);
        }
        src += 16;
        if (srcBufEnd == src) {
            srcNode += 4;
            src = g->rd32(srcNode);
            srcBufEnd = src + 0x200;
        }
        g->wr32(out, kept + 0x10);
        if (kept + 0x10 == g->rd32(out + 8)) {
            uint32_t node = g->rd32(out + 12);
            g->wr32(out + 12, node + 4);
            uint32_t nb = g->rd32(node + 4);
            g->wr32(out + 4, nb);
            g->wr32(out + 8, nb + 0x200);
            g->wr32(out, nb);
        }
    }
    return out;
}

void RPopUpImageRect(const RGuest70 *g, uint32_t out, uint32_t self, const uint32_t f[4], uint32_t scratch, RMsg113 msg,
                     RCall8 stret, RCallPair151 size, RCall8 superRect)
{
    uint32_t item = msg(self, "menuItem", 0, 0);
    uint32_t image = msg(item, "image", 0, 0);
    uint32_t title = msg(msg(self, "menuItem", 0, 0), "title", 0, 0);
    if (image != 0 && msg(title, "length", 0, 0) == 0) {
        stret(scratch, msg(self, "controlView", 0, 0), 0, 0, 0, 0, 0, 0);
        float bw = bitsf(g->rd32(scratch + 8)), bh = bitsf(g->rd32(scratch + 12));
        uint64_t sz = size(image, 0, 0, 0);
        float iw = bitsf((uint32_t)sz), ih = bitsf((uint32_t)(sz >> 32));
        float w = bw - (bh + 12.0f);
        g->wr32(out, fbits(9.0f));
        g->wr32(out + 4, fbits((ih - bh) * -0.5f));
        g->wr32(out + 8, fbits(w < iw ? w : iw));
        g->wr32(out + 12, fbits(ih));
        return;
    }
    superRect(out, f[0], f[1], f[2], f[3], 0, 0, 0);
}

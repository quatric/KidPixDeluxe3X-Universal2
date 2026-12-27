#include "RLeaf206.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static uint16_t rd16u(const RGuest70 *g, uint32_t a)
{
    return (uint16_t)(rb(g, a) | (rb(g, a + 1) << 8));
}

uint32_t RUnpackPackedPixmap(const RGuest70 *g, uint32_t src, RCall8 alloc)
{
    uint32_t extra = 0;
    if ((rb(g, src + 6) & 8) != 0) extra = rd16u(g, src + 8);
    uint16_t rows = rd16u(g, src + 2);
    int16_t rowBytes = (int16_t)rd16u(g, src + 4);
    uint32_t total = extra + 8 + (uint32_t)((int32_t)rowBytes * (uint32_t)rows);
    uint32_t dst = alloc(total, 0, 0, 0, 0, 0, 0, 0);
    if (dst == 0) return 0;
    for (uint32_t i = 0; i < extra + 8; i++)
        g->wr8(dst + i, rb(g, src + i));
    g->wr8(dst + 7, 0);
    g->wr8(dst + 6, (uint8_t)(rb(g, src + 6) & 0xf0));
    uint32_t rowOut = dst + extra + 8;
    uint32_t in = src + extra + 8;
    int16_t left = (int16_t)rows;
    while (--left != -1) {
        uint32_t rowEnd = in + rd16u(g, in) + 2;
        in += 2;
        uint32_t out = rowOut;
        while (in + 1 < rowEnd) {
            uint8_t c = rb(g, in);
            if ((c & 0x80) == 0) {
                uint32_t n = (uint8_t)(c + 1);
                uint32_t s = in + 1;
                for (uint32_t k = 0; k < n; k++)
                    g->wr8(out++, rb(g, s + k));
                in = s + n;
            } else {
                uint32_t n = (uint8_t)((c & 0x7f) + 1);
                uint8_t v = rb(g, in + 1);
                for (uint32_t k = 0; k < n; k++)
                    g->wr8(out++, v);
                in += 2;
            }
        }
        rowOut += (uint16_t)rowBytes;
        in = rowEnd;
    }
    return dst;
}

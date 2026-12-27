#include "RLeaf195.h"
#include <string.h>

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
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

uint32_t RPutBits(const RGuest70 *g, uint32_t w, uint32_t nbits, uint32_t value, uint32_t scratch, RVcall75 vcall)
{
    for (;;) {
        if (g->rd32(w + 0x10) != g->rd32(w + 8)) {
            if ((int16_t)g->rd16(w + 0x14) != 0) {
                g->wr32(w + 4, 0);
                uint32_t r = vcall(w, 0x10, g->rd32(w + 0x10), 1, w + 0x16, 0, 0);
                if (r == 0) g->wr16(w + 0x14, 0);
                if (g->rd32(w + 4) != 0) return g->rd32(w + 4);
            }
            vcall(w, 8, scratch, 0, 0, 0, 0);
            uint32_t cur = g->rd32(w + 8);
            uint32_t r = 0;
            int call = 0;
            if (cur < g->rd32(scratch)) {
                if (g->rd32(w + 0xc) != 0 || nbits < 8) {
                    r = vcall(w, 0xc, cur, 1, w + 0x16, 0, 0);
                    call = 1;
                }
            } else {
                r = vcall(w, 0x10, cur + 1, 0, 0, 0, 0);
                call = 1;
            }
            if (call) {
                if (r != 0) return g->rd32(w + 4);
                cur = g->rd32(w + 8);
            }
            g->wr32(w + 0x10, cur);
        }
        uint32_t avail = 8 - g->rd32(w + 0xc);
        g->wr16(w + 0x14, 1);
        uint8_t mask = (uint8_t)(0xff >> (g->rd32(w + 0xc) & 0x1f));
        uint8_t cached = rb(g, w + 0x16);
        if (nbits < avail) {
            uint8_t sh = (uint8_t)(avail - nbits);
            uint8_t v = (uint8_t)(value << (sh & 0x1f));
            g->wr8(w + 0x16, (uint8_t)((~(mask & (uint8_t)(0xff << (sh & 0x1f))) & cached) | (mask & v)));
            g->wr32(w + 0xc, g->rd32(w + 0xc) + nbits);
            g->wr32(w + 4, 0);
            return 0;
        }
        nbits -= avail;
        g->wr8(w + 0x16, (uint8_t)((mask & (uint8_t)(value >> (nbits & 0x1f))) | (~mask & cached)));
        value &= 0xffffffffu >> ((0x20 - nbits) & 0x1f);
        g->wr32(w + 8, g->rd32(w + 8) + 1);
        g->wr32(w + 0xc, 0);
    }
}

void RScaleChannelBuffers(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RDouble2_118 rate)
{
    uint32_t n = g->rd32(p);
    float scale = (float)rate(a, b);
    for (uint32_t e = p + 4; e != p + 4 + n * 12; e += 12) {
        uint32_t stride = g->rd32(e), size = g->rd32(e + 4), data = g->rd32(e + 8);
        if (data == 0 || (size >> 2) == 0) continue;
        uint32_t off = 0;
        for (uint32_t i = 0; i != stride; i++, off += 4) {
            uint32_t f = data + off;
            uint32_t end = data + (size >> 2) * 4 + off;
            while (f != end) {
                for (uint32_t k = 0; k < 4; k++)
                    g->wr32(f + k * stride * 4, fbits(bitsf(g->rd32(f + k * stride * 4)) * scale));
                f += stride * 16;
            }
        }
    }
}

void RPrintGradient(const RGuest70 *g, uint32_t p, uint32_t out, const char *text, RPuts178 puts, RPutNum178 putNum,
                    RCall8 color, RCall8 endl)
{
    const char *t = text ? text : "";
    puts(out, t);
    uint8_t type = rb(g, p);
    const char *name = 0;
    if (type == 0x12)
        name = "radial gradient";
    else if (type == 0x10)
        name = "linear gradient";
    if (name) {
        puts(out, "{");
        puts(out, name);
        puts(out, " =");
        endl(out, 0, 0, 0, 0, 0, 0, 0);
        uint32_t d = g->rd32(p + 8);
        for (uint8_t i = 0; i < rb(g, d + 0x18); i++) {
            puts(out, t);
            puts(out, "\t{ratio = ");
            putNum(out, rb(g, d + 0x19 + i * 5u));
            puts(out, ", color = ");
            color(out, d + 0x1a + i * 5u, 0, 0, 0, 0, 0, 0);
            puts(out, "}");
            endl(out, 0, 0, 0, 0, 0, 0, 0);
        }
        puts(out, t);
        puts(out, "}");
    } else if (type == 0) {
        puts(out, "{solid color = ");
        color(out, p + 8, 0, 0, 0, 0, 0, 0);
        puts(out, "}");
    } else if (type == 0x40 || type == 0x41) {
        puts(out, "{");
        puts(out, type == 0x41 ? "clipped bitmap" : "tiled bitmap");
        puts(out, " = {}}");
    }
    if (text != 0) endl(out, 0, 0, 0, 0, 0, 0, 0);
}

uint32_t RDecodeIndexedBitmap(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t scratch, RCall8 base,
                              RCall8 mallocF, RCall8 uncompress, RCall8 freeF)
{
    uint32_t r = base(p1, p2, p3, 0, 0, 0, 0, 0);
    if (r != 0) return r;
    uint32_t hdr = g->rd32(g->rd32(p1 + 0x28));
    uint32_t h = g->rd32(p1 + 0x28);
    g->wr8(p1 + 0x2c, rb(g, hdr));
    g->wr16(h + 8, (int16_t)g->rd16(hdr + 1));
    g->wr16(h + 10, (int16_t)g->rd16(hdr + 3));
    uint8_t code = rb(g, p1 + 0x2c);
    uint32_t data, rowBytes;
    if (code == 4) {
        g->wr32(p1 + 0x30, (uint32_t)g->rd16(hdr + 5) + 1);
        data = hdr + 7;
        rowBytes = (uint32_t)g->rd16(h + 8) * 2;
    } else if (code == 5) {
        g->wr32(p1 + 0x30, g->rd32(hdr + 5) + 1);
        data = hdr + 9;
        rowBytes = (uint32_t)g->rd16(h + 8) << 2;
    } else if (code == 3) {
        g->wr32(p1 + 0x30, (uint32_t)rb(g, hdr + 5) + 1);
        data = hdr + 6;
        rowBytes = g->rd16(h + 8);
    } else {
        return 1;
    }
    g->wr32(h + 0xc, rowBytes);
    g->wr8(p1 + 0x2c, (uint8_t)(1u << (code & 0x1f)));
    uint32_t size = (uint32_t)g->rd16(h + 10) * g->rd32(h + 0xc) + g->rd32(p1 + 0x30) * 3;
    g->wr32(scratch, size);
    uint32_t dest = mallocF(size, 0, 0, 0, 0, 0, 0, 0);
    if (dest != 0) {
        if (uncompress(dest, scratch, data, g->rd32(h + 4) - (data - g->rd32(h)), 0, 0, 0, 0) == 0) {
            g->wr32(p1 + 0x34, dest);
            return 0;
        }
        freeF(dest, 0, 0, 0, 0, 0, 0, 0);
    }
    return 1;
}

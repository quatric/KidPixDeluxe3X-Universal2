#include "RLeaf71.h"
#include <string.h>

void RSwapHeld(const RGuest70 *g, uint32_t obj, void (*release)(uint32_t), void (*retain)(uint32_t))
{
    uint32_t owner = g->rd32(obj + 0x14), cur = g->rd32(owner + 0x54), nw = g->rd32(obj + 0x20);
    if (cur != nw) {
        release(cur);
        g->wr32(g->rd32(obj + 0x14) + 0x54, g->rd32(obj + 0x20));
        retain(g->rd32(obj + 0x20));
        g->wr32(obj + 0x20, cur);
    }
}

void RSyncFromOwner(const RGuest70 *g, uint32_t obj, void (*copy)(uint32_t, uint32_t, uint32_t), void (*done)(void))
{
    uint32_t o = g->rd32(obj + 4);
    if (o == 0) return;
    g->wr8(obj + 0x218, 0);
    g->wr32(obj + 0x2c, g->rd32(obj + 0xc));
    copy(obj + 0x34, o + 0x34, g->rd32(obj + 0xc));
    done();
}

void RLinkOwner(const RGuest70 *g, uint32_t obj, uint32_t item, void (*call)(void))
{
    if (item == 0) {
        uint32_t o = g->rd32(obj + 8);
        if (o != 0 && g->rd32(o + 0x48) == obj) g->wr32(o + 0x48, 0);
    } else if (g->rd32(obj + 0x14) != 0) {
        g->wr32(item + 0x48, obj);
    }
    call();
}

uint32_t RPushOwnerChain(const RGuest70 *g, uint32_t obj, uint32_t item, uint32_t (*read)(uint32_t, uint32_t),
                         uint32_t (*fail)(void))
{
    if (read(item, obj + 0x1c) != 0) return fail();
    uint32_t o = g->rd32(obj + 8);
    g->wr16(obj + 0x2c, g->rd16(o + 0x32));
    uint32_t head = g->rd32(o + 0x44);
    g->wr32(obj + 0x14, head);
    if (head != 0) g->wr32(head + 0x18, obj);
    g->wr32(o + 0x44, obj);
    return 0;
}

uint32_t RRefreshRecord(const RGuest70 *g, uint32_t obj, uint32_t (*make)(uint32_t, uint32_t, uint32_t))
{
    uint32_t rec = g->rd32(obj + 0x20), r = 0;
    if (rec != 0) {
        r = rec;
        if (g->rd32(rec + 4) != 0 && (g->rd32(rec + 0x18) & 0xff) != 0) {
            r = make(obj, g->rd32(rec + 0x10), g->rd32(rec + 0x14));
            g->wr32(obj + 0x20, r);
        }
    }
    return r;
}

void RAppendNode(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, uint32_t (*alloc)(void))
{
    uint32_t n = alloc();
    g->wr32(n + 4, 0);
    g->wr32(n, a);
    g->wr32(n + 8, b);
    uint32_t tail = g->rd32(obj + 0x70);
    if (tail == 0)
        g->wr32(obj + 0x6c, n);
    else
        g->wr32(tail + 4, n);
    g->wr32(obj + 0x70, n);
}

void RIncRefAtZero(const RGuest70 *g, uint32_t obj, void (*plain)(void), void (*both)(void))
{
    uint32_t v = g->rd32(obj + 0x5c) + 1;
    g->wr32(obj + 0x5c, v);
    if (v == 0) {
        uint32_t f = g->rd32(obj + 0x60);
        if ((f & 1) == 0 || (f & 2) == 0)
            plain();
        else
            both();
    }
}

int RInstallDefaults3(const RGuest70 *g, uint32_t obj, int (*base)(uint32_t), uint32_t a, uint32_t b, uint32_t c)
{
    if (!base(obj)) return 0;
    if (g->rd32(obj + 100) == 0) g->wr32(obj + 100, a);
    if (g->rd32(obj + 0x6c) == 0) g->wr32(obj + 0x6c, b);
    if (g->rd32(obj + 0x74) == 0) g->wr32(obj + 0x74, c);
    return 1;
}

int RInstallDefault1(const RGuest70 *g, uint32_t obj, int (*base)(uint32_t), int (*sub)(uint32_t), uint32_t d)
{
    if (!base(obj) || !sub(obj + 100)) return 0;
    if (g->rd32(obj + 0x70) == 0) g->wr32(obj + 0x70, d);
    return 1;
}

int RForeignPid(int32_t v, int32_t pid)
{
    return (uint32_t)(v + 1) > 1 && v != pid;
}

void RCopyRecord10(uint32_t *dst, const uint32_t *src, uint32_t p, void (*refresh)(uint32_t *))
{
    memcpy(dst, src, 10 * sizeof *dst);
    refresh(dst);
    if (p != dst[10]) {
        dst[10] = p;
        refresh(dst);
    }
}

void RInitSpan(uint8_t *s, int want, uint32_t size, void (*grow)(void))
{
    uint32_t z = 0;
    memcpy(s, &z, 4);
    memcpy(s + 4, &z, 4);
    memcpy(s + 8, &z, 4);
    memcpy(s + 0xc, &z, 4);
    memcpy(s + 0x14, &z, 4);
    memcpy(s + 0x1c, &size, 4);
    if (want) grow();
}

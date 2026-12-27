#include "RLeaf167.h"

static uint32_t fbits(float f)
{
    union
    {
        uint32_t u;
        float f;
    } c;
    c.f = f;
    return c.u;
}
static float bitsf(uint32_t u)
{
    union
    {
        uint32_t u;
        float f;
    } c;
    c.u = u;
    return c.f;
}
static int16_t sh(const RGuest70 *g, uint32_t a)
{
    return (int16_t)g->rd16(a);
}

void RAddScanEdge(const RGuest70 *g, uint32_t table, uint32_t p1, uint32_t p2, uint32_t bucketVtable, uint32_t scratch,
                  RCall8 alloc, RCall8 insertBucket, RCall8 appendEdge)
{
    if (sh(g, p1 + 2) == sh(g, p2 + 2)) return;
    uint32_t e = alloc(0x14, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(e, (uint32_t)(int32_t)sh(g, p1 + 2));
    g->wr32(e + 4, (uint32_t)(int32_t)sh(g, p2));
    if (sh(g, p1 + 2) < sh(g, p2 + 2)) {
        g->wr32(e, (uint32_t)(int32_t)sh(g, p2 + 2));
        g->wr32(e + 4, (uint32_t)(int32_t)sh(g, p1));
    }
    int32_t dx = (int32_t)sh(g, p2) - (int32_t)sh(g, p1);
    int32_t dy = (int32_t)sh(g, p2 + 2) - (int32_t)sh(g, p1 + 2);
    g->wr32(e + 8, (uint32_t)dx);
    g->wr32(e + 12, (uint32_t)dy);
    if (dy < 0) {
        g->wr32(e + 12, (uint32_t)-dy);
        g->wr32(e + 8, (uint32_t)-dx);
    }
    g->wr32(e + 16, g->rd32(e + 12));
    uint32_t low = sh(g, p1 + 2) <= sh(g, p2 + 2) ? p1 : p2;
    int32_t y = sh(g, low + 2);
    uint32_t sentinel = table + 4, node = g->rd32(sentinel);
    while (node != sentinel && (int32_t)g->rd32(g->rd32(node + 8) + 0xc) < y)
        node = g->rd32(node);
    uint32_t bucket;
    if (node == sentinel || y != (int32_t)g->rd32(g->rd32(node + 8) + 0xc)) {
        bucket = alloc(0x10, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(bucket + 4, bucket + 4);
        g->wr32(bucket + 8, bucket + 4);
        g->wr32(bucket, bucketVtable);
        g->wr32(bucket + 12, (uint32_t)y);
        g->wr32(scratch, bucket);
        insertBucket(sentinel, node, scratch, 0, 0, 0, 0, 0);
    } else {
        bucket = g->rd32(node + 8);
    }
    g->wr32(scratch, bucket);
    g->wr32(scratch + 4, e);
    appendEdge(bucket + 4, bucket + 4, scratch + 4, 0, 0, 0, 0, 0);
}

void RFrameGridLayout(const RGuest70 *g, uint32_t self, uint32_t scratch, RCall8 frame, RDoubleCall111 widthF,
                      RDoubleCall111 heightF, RCall8 count, RCall8 item, RCall8 setFrame)
{
    frame(scratch, self, 0, 0, 0, 0, 0, 0);
    float q = bitsf(g->rd32(scratch + 8)) / (float)widthF(self);
    if (q <= 0.0f) q = 0.0f;
    uint32_t cols = q >= 4294967296.0f ? 0xffffffffu : (uint32_t)q;
    uint32_t ds = g->rd32(self + 80);
    uint32_t n = count(ds, 0, 0, 0, 0, 0, 0, 0);
    if (cols == 0) return;
    for (uint32_t i = 0; i != n; i++) {
        uint32_t it = item(ds, i, 0, 0, 0, 0, 0, 0);
        float h = (float)heightF(self), w = (float)widthF(self);
        float h2 = (float)heightF(self), w2 = (float)widthF(self);
        setFrame(it, fbits((float)(i % cols) * w2), fbits((float)(i / cols) * h2), fbits(w), fbits(h), 0, 0, 0);
    }
}

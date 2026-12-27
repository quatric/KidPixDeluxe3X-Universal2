#include "RLeaf220.h"
#include <string.h>

static double rd64(const RGuest70 *g, uint32_t a)
{
    uint32_t w[2] = {g->rd32(a), g->rd32(a + 4)};
    double v;
    memcpy(&v, w, 8);
    return v;
}

static void wr64(const RGuest70 *g, uint32_t a, double v)
{
    uint32_t w[2];
    memcpy(w, &v, 8);
    g->wr32(a, w[0]);
    g->wr32(a + 4, w[1]);
}

void RChoosePrintResolution(const RGuest70 *g, uint32_t settings, uint32_t scratch, const RPrintResolutionOps *ops)
{
    uint32_t countAddr = scratch, printerAddr = scratch + 4, cand = scratch + 8, best = scratch + 0x18;
    g->wr32(countAddr, 0);
    if (ops->getCurrentPrinter(settings, printerAddr, 0, 0, 0, 0, 0, 0) == 0)
        ops->resolutionCount(g->rd32(printerAddr), countAddr, 0, 0, 0, 0, 0, 0);
    uint32_t count = g->rd32(countAddr);
    if (count > 1) {
        wr64(g, best, 0.0);
        wr64(g, best + 8, 0.0);
        for (uint32_t i = 1; i <= count; i++) {
            if (ops->indexedResolution(g->rd32(printerAddr), i, cand, 0, 0, 0, 0, 0) == 0) {
                double h = rd64(g, cand), v = rd64(g, cand + 8);
                if (h == v && rd64(g, best) < h) {
                    wr64(g, best, h);
                    wr64(g, best + 8, v);
                }
            }
        }
        if (rd64(g, best) == 0.0) ops->setResolution(settings, best, 0, 0, 0, 0, 0, 0);
    }
}

void RDirAppendEntry(const RGuest70 *g, uint32_t dir, uint32_t name, uint32_t a, uint32_t dataPtr, uint32_t size,
                     uint32_t c, uint32_t d, uint32_t maxEntries, uint32_t maxBytes, uint32_t entryScratch,
                     uint32_t nameScratch, const RDirAppendOps *ops)
{
    if (name == 0 || dataPtr == 0 || size == 0) return;
    for (uint32_t p = name;; p++) {
        uint32_t w = g->rd32(p & ~3u) >> ((p & 3u) * 8);
        if ((uint8_t)w == '/') return;
        if ((uint8_t)w == 0) break;
    }
    uint32_t count = (g->rd32(dir + 4) - g->rd32(dir)) / 12;
    if (count < g->rd32(maxEntries) && size + g->rd32(dir + 0xc) <= g->rd32(maxBytes)) {
        ops->makeName(nameScratch, dir + 0x14, name, 0, 0, 0, 0, 0);
        ops->buildEntry(entryScratch, nameScratch, a, dataPtr, size, c, d, 0);
        ops->pushEntry(dir, entryScratch, 0, 0, 0, 0, 0, 0);
        ops->destroyEntry(entryScratch, 0, 0, 0, 0, 0, 0, 0);
        ops->disposeName(nameScratch, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(dir + 0xc, g->rd32(dir + 0xc) + size);
        uint32_t add = ops->entrySize(g->rd32(dir + 4) - 0xc, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(dir + 0x10, g->rd32(dir + 0x10) + add);
    }
}

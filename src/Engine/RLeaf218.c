#include "RLeaf218.h"

static uint8_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}
static uint16_t u16(const RGuest70 *g, uint32_t a)
{
    return (uint16_t)(rb(g, a) | (rb(g, a + 1) << 8));
}
static uint32_t u32(const RGuest70 *g, uint32_t a)
{
    return (uint32_t)u16(g, a) | ((uint32_t)u16(g, a + 2) << 16);
}

static void notify(const RGuest70 *g, uint32_t obj, uint32_t evt, const RMovieControllerOps *ops)
{
    uint32_t cb = g->rd32(obj + 0x54);
    if (cb != 0) ops->notify(obj, evt, g->rd32(obj + 0x58), 0, 0, 0, 0, 0);
}

uint32_t RMovieControllerAction(const RGuest70 *g, uint32_t mc, int16_t action, uint32_t param3, uint32_t obj,
                                uint32_t evtScratch, uint32_t outScratch, const RMovieControllerOps *ops)
{
    int16_t nest = (int16_t)g->rd16(obj + 0x60);
    g->wr16(obj + 0x60, (int16_t)(nest + 1));
    uint32_t result = 0;
    if (nest == 0) {
        switch (action) {
        case 8:
            if (param3 == 0) {
                g->wr32(outScratch, 0);
                ops->doAction(mc, 0x2a, outScratch, 0, 0, 0, 0, 0);
                if (g->rd32(outScratch) != 0) g->wr32(obj + 0x30, g->rd32(outScratch));
                ops->doAction(mc, 8, 0, 0, 0, 0, 0, 0);
                uint32_t t = ops->getCurrentTime(mc, 0, 0, 0, 0, 0, 0, 0);
                g->wr32(obj + 0x24, t);
                g->wr16(evtScratch, (int16_t)((t != g->rd32(obj + 0x1c)) * 3 + 2));
                g->wr16(obj + 0x70, 0);
            } else {
                g->wr16(evtScratch, 4);
                g->wr32(obj + 0x30, param3);
                ops->doAction(mc, 8, param3, 0, 0, 0, 0, 0);
                g->wr16(obj + 0x70, 1);
            }
            notify(g, obj, evtScratch, ops);
            result = 1;
            break;
        case 0xc:
            g->wr32(obj + 0x24, g->rd32(param3));
            g->wr16(evtScratch, 3);
            notify(g, obj, evtScratch, ops);
            break;
        case 0xe: {
            int16_t v = 0;
            int32_t p = (int32_t)g->rd32(param3);
            if (0 < p) {
                v = (int16_t)p;
                if (v < 0) v = (int16_t)(v + 0xff);
                v = (int16_t)(v >> 8);
            }
            g->wr16(obj + 0x34, v);
            break;
        }
        case 0x1a: {
            uint32_t win = g->rd32(obj + 0x48);
            uint32_t port = ops->getWindowPort(win, 0, 0, 0, 0, 0, 0, 0);
            ops->setPort(port, 0, 0, 0, 0, 0, 0, 0);
            ops->invalWindowRect(win, obj + 0x4c, 0, 0, 0, 0, 0, 0);
            ops->getControllerBounds(g->rd32(obj + 0x5c), obj + 0x4c, 0, 0, 0, 0, 0, 0);
            ops->invalWindowRect(win, obj + 0x4c, 0, 0, 0, 0, 0, 0);
            g->wr16(evtScratch, 1);
            notify(g, obj, evtScratch, ops);
            break;
        }
        case 0x1d:
            g->wr32(obj + 0x28, g->rd32(param3));
            break;
        case 0x1e: {
            uint32_t v = g->rd32(param3);
            g->wr32(obj + 0x2c, v);
            ops->doAction(g->rd32(obj + 0x5c), 0x22, v != 0, 0, 0, 0, 0, 0);
            break;
        }
        default:
            break;
        }
    }
    g->wr16(obj + 0x60, (int16_t)((int16_t)g->rd16(obj + 0x60) - 1));
    return result;
}

uint64_t RTwoLevelLookup(const RGuest70 *g, uint32_t key, uint16_t sub, uint32_t start, uint32_t firstMap,
                         uint32_t defaultAddr, RCall8 deref, RCall8 found, void (*setErr)(uint32_t code))
{
    uint64_t result = (uint64_t)g->rd32(defaultAddr) | ((uint64_t)g->rd32(defaultAddr + 4) << 32);
    uint32_t map = start != 0 ? start : firstMap;
    while (map != 0) {
        uint32_t rec = deref(map, 0, 0, 0, 0, 0, 0, 0);
        uint32_t idx = deref(g->rd32(rec + 0x20), 0, 0, 0, 0, 0, 0, 0);
        int16_t lo = 0;
        uint32_t hi = (uint16_t)(u16(g, idx + 2) + 1);
        uint32_t row = 0;
        int gotRow = 0;
        for (;;) {
            uint32_t mid = (uint32_t)((int32_t)(hi + (uint32_t)(int32_t)lo) >> 1);
            if ((int16_t)mid == lo) break;
            uint32_t k = u32(g, idx + 4 + (mid - 1) * 8);
            if (k < key) {
                lo = (int16_t)mid;
                continue;
            }
            if (key < k) {
                hi = mid;
                continue;
            }
            row = idx + u16(g, idx + 8 + (mid - 1) * 8);
            gotRow = 1;
            break;
        }
        if (gotRow) {
            int16_t lo2 = 0;
            uint32_t hi2 = (uint16_t)(u16(g, row) + 1);
            for (;;) {
                uint32_t mid = (uint32_t)((int32_t)(hi2 + (uint32_t)(int32_t)lo2) >> 1);
                if ((int16_t)mid == lo2) break;
                uint16_t sid = u16(g, row + ((mid - 1) * 2 + 1) * 2);
                if (sub > sid) {
                    lo2 = (int16_t)mid;
                    continue;
                }
                if (sub < sid) {
                    hi2 = mid;
                    continue;
                }
                result = found(map, u16(g, row + ((mid - 1) * 2 + 2) * 2), 0, 0, 0, 0, 0, 0);
                setErr(0);
                return result;
            }
        }
        if (start != 0) break;
        map = g->rd32(rec + 4);
    }
    setErr(0x28a3);
    return result;
}

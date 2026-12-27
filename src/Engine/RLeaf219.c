#include "RLeaf219.h"

uint32_t RPlayerVirtualQuery(const RGuest70 *g, uint32_t player, uint32_t mutexBase, RCall8 call)
{
    uint32_t vt = g->rd32(player);
    uint32_t sub = (g->rd32(vt - 12) - 0xd) + mutexBase + 0x20;
    return call(sub, g->rd32(g->rd32(sub) + 0x94), 0, 0, 0, 0, 0, 0);
}

void RStoreUrlPath(const RGuest70 *g, uint32_t name, uint32_t url, RCall8 alloc, RCall8 fsRepURL, RCall8 slotFor,
                   RCall8 release)
{
    uint32_t buf = alloc(0x401, 0, 0, 0, 0, 0, 0, 0);
    if ((uint8_t)fsRepURL(url, 1, buf, 0x400, 0, 0, 0, 0) == 0) {
        if (buf != 0) release(buf, 0, 0, 0, 0, 0, 0, 0);
    } else {
        g->wr32(slotFor(name, 0, 0, 0, 0, 0, 0, 0), buf);
    }
}

void RStoreStringPath(const RGuest70 *g, uint32_t name, uint32_t str, RCall8 maxSize, RCall8 alloc, RCall8 fsRepString,
                      RCall8 slotFor, RCall8 release)
{
    if (str == 0) return;
    uint32_t size = maxSize(str, 0, 0, 0, 0, 0, 0, 0);
    if (size == 0) return;
    uint32_t buf = alloc(size + 1, 0, 0, 0, 0, 0, 0, 0);
    if (buf == 0) return;
    if ((uint8_t)fsRepString(str, buf, size, 0, 0, 0, 0, 0) == 0)
        release(buf, 0, 0, 0, 0, 0, 0, 0);
    else
        g->wr32(slotFor(name, 0, 0, 0, 0, 0, 0, 0), buf);
}

uint32_t RCaptureStop(const RGuest70 *g, uint32_t flagsAddr, uint32_t session, uint32_t output, uint32_t ret,
                      const RCaptureStopOps *ops)
{
    g->wr32(flagsAddr, g->rd32(flagsAddr) | 4);
    ops->stopRunning(session, 0, 0, 0, 0, 0, 0, 0);
    ops->recordToOutput(output, 0, 2, 0, 0, 0, 0, 0);
    while ((g->rd32(flagsAddr) & 3) == 1)
        ops->runLoopBrief(0, 0, 0, 0, 0, 0, 0, 0);
    ops->startRunning(session, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(flagsAddr, g->rd32(flagsAddr) & 0xfffffffb);
    ops->recordedDuration(ret, output, 0, 0, 0, 0, 0, 0);
    ops->setDelegate(output, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(flagsAddr, g->rd32(flagsAddr) & 0xfffffff7);
    return ret;
}

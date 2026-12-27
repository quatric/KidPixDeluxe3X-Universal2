#include "RLeaf125.h"

uint32_t REndConstruction(const RGuest70 *g, uint32_t self, RCall8 end, RMsg113 msg)
{
    uint32_t chunk = g->rd32(self + 4), result = 1;
    if (chunk != 0 && end != 0) {
        result = end(chunk, g->rd32(self + 12), g->rd32(self + 8), 0, 0, 0, 0, 0) & 0xff;
        chunk = g->rd32(self + 4);
    }
    msg(chunk, "release", 0, 0);
    g->wr32(self + 4, 0);
    msg(g->rd32(self + 8), "release", 0, 0);
    g->wr32(self + 8, 0);
    g->wr32(self + 16, 0);
    g->wr32(self + 20, 0);
    return result;
}

uint32_t RInitChunksGroup(const RGuest70 *g, uint32_t self, uint32_t identifier, uint32_t category, uint16_t start,
                          RCall8 superInit, RCall8 create, RCall8 release)
{
    uint32_t obj = superInit(self, 0, 0, 0, 0, 0, 0, 0);
    if (obj != 0) {
        uint32_t dict = create(0, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(obj + 12, dict);
        if (dict != 0) {
            g->wr32(obj + 8, category);
            g->wr32(obj + 4, identifier);
            g->wr16(obj + 16, (int16_t)start);
            return obj;
        }
    }
    release(obj, 0, 0, 0, 0, 0, 0, 0);
    return 0;
}

uint32_t REndXmlDocument(const RGuest70 *g, uint32_t self, uint32_t dataClass, uint32_t writerClass, RCall8 endDoc,
                         RCall8 flush, RCall8 thrower, RMsg113 msg)
{
    if (g->rd32(self + 8) == 0) return 0;
    int32_t n = (int32_t)endDoc(g->rd32(self + 8), 0, 0, 0, 0, 0, 0, 0);
    if (n != -1) {
        g->wr32(self + 12, g->rd32(self + 12) + (uint32_t)n);
        n = (int32_t)flush(g->rd32(self + 8), 0, 0, 0, 0, 0, 0, 0);
        if (n != -1) {
            g->wr32(self + 12, g->rd32(self + 12) + (uint32_t)n);
            uint32_t buf = g->rd32(self + 4);
            return msg(dataClass, "dataWithBytes:length:", g->rd32(buf), g->rd32(buf + 4));
        }
    }
    return thrower(msg(writerClass, "exceptionFromLastError", 0, 0), 0, 0, 0, 0, 0, 0, 0);
}

float RChannelVolume(const RGuest70 *g, uint32_t self, uint32_t channel, RFloat2_125 volume, RMsg113 msg)
{
    if (channel < msg(self, "channelCount", 0, 0)) return volume(g->rd32(self + 8), channel);
    return 0.0f;
}

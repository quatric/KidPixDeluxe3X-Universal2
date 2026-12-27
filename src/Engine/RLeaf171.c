#include "RLeaf171.h"

void RFileReadBytes(const RGuest70 *g, uint32_t self, uint32_t buf, uint32_t countAddr, RVcall75 vcall, RCall8 readF,
                    RCall8 emptyRegular, RCall8 errnoF, RCall8 lastError, RCall8 report)
{
    uint32_t code;
    if ((uint8_t)vcall(self, 0x18, 0, 0, 0, 0, 0) == 0) {
        code = 0x286f;
    } else if (buf == 0) {
        code = 0x286e;
    } else {
        uint32_t fd = g->rd32(self + 4);
        uint32_t n = readF(fd, buf, g->rd32(countAddr), 0, 0, 0, 0, 0);
        if (n == 0xffffffffu) {
            int again = g->rd32(countAddr) == 0;
            while (again) {
                uint32_t r = emptyRegular(fd, 0, 0, 0, 0, 0, 0, 0);
                if (r == 1) {
                    g->wr32(countAddr, 0);
                    report(0, 0, 0, 0, 0, 0, 0, 0);
                    return;
                }
                if (r == 0) break;
                again = errnoF(0, 0, 0, 0, 0, 0, 0, 0) == 4;
            }
            g->wr32(countAddr, 0xffffffffu);
            code = lastError(0, 0, 0, 0, 0, 0, 0, 0);
        } else {
            g->wr32(countAddr, n);
            code = 0;
        }
    }
    report(code, 0, 0, 0, 0, 0, 0, 0);
}

uint32_t RAppendResourceChunk(const RGuest70 *g, uint32_t self, uint32_t chunk, uint32_t category, uint32_t identifier,
                              uint32_t writeCb, RMsg113 msg, RCall8 closeRes, RCall8 newRes, RCall8 makeChunk,
                              RCall8 idConv, RCall8 write, RCall8 err)
{
    uint32_t idValue = 0;
    if ((uint8_t)msg(chunk, "isComposite", 0, 0) != 0 || (idValue = msg(identifier, "integerValue", 0, 0)) == 0)
        return err(0, 0, 0, 0, 0, 0, 0, 0);
    int ready = 0;
    if (((g->rd32((self + 8) & ~3u) >> (((self + 8) & 3u) * 8)) & 0xff) == 0) {
        closeRes(g->rd32(self + 4), 0, 0, 0, 0, 0, 0, 0);
        g->wr32(self + 4, 0);
    } else if (g->rd32(self + 4) != 0) {
        ready = 1;
    }
    if (!ready) {
        uint32_t res = newRes(0, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(self + 4, res);
        if (res == 0) return err(0, 0, 0, 0, 0, 0, 0, 0);
        g->wr8(self + 8, 1);
    }
    uint32_t obj = makeChunk(chunk, category, 0, 0, 0, 0, 0, 0);
    if (obj != 0) {
        uint32_t len = msg(msg(obj, "data", 0, 0), "length", 0, 0);
        uint32_t bytes = msg(msg(obj, "data", 0, 0), "bytes", 0, 0);
        uint32_t id = idConv(identifier, 0, 0, 0, 0, 0, 0, 0);
        if (write(g->rd32(self + 4), id, idValue & 0xffff, 0, bytes, len, writeCb, obj) == 0) return 0;
    }
    uint32_t e = err(3, 0, 0, 0, 0, 0, 0, 0);
    msg(obj, "release", 0, 0);
    return e;
}

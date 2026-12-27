#include "RLeaf209.h"

void RValidatePublishForm(const RGuest70 *g, uint32_t self, uint32_t wsClass, uint32_t sep, RMsg113 msg)
{
    int32_t en = 0;
    uint32_t ws;
    if (msg(msg(g->rd32(self + 52), "stringValue", 0, 0), "length", 0, 0) != 0 &&
        (uint8_t)msg(g->rd32(self + 56), "isEnabled", 0, 0) != 0 &&
        (ws = msg(wsClass, "whitespaceAndNewlineCharacterSet", 0, 0)) != 0 &&
        msg(msg(msg(g->rd32(self + 60), "stringValue", ws, 0), "stringByTrimmingCharactersInSet:", ws, 0), "length", 0,
            0) != 0 &&
        msg(msg(msg(g->rd32(self + 64), "stringValue", ws, 0), "stringByTrimmingCharactersInSet:", ws, 0), "length", 0,
            0) != 0) {
        uint32_t flags = g->rd32(self + 152);
        if ((flags & 2) == 0) {
            flags = (flags & 0xfffffffbu) | 2;
            g->wr32(self + 152, flags);
            uint32_t tags = msg(g->rd32(self + 68), "stringValue", ws, 0);
            uint32_t len = msg(tags, "length", 0, 0);
            if (len > 1) {
                uint32_t parts = msg(tags, "componentsSeparatedByString:", sep, 0);
                uint32_t n = msg(parts, "count", 0, 0);
                if (n != 0) {
                    uint32_t i = 0;
                    do {
                        uint32_t piece = msg(parts, "objectAtIndex:", i, 0);
                        uint32_t l = msg(msg(piece, "stringByTrimmingCharactersInSet:", ws, 0), "length", 0, 0);
                        if (l == 1 || l > 0x1e) break;
                        i++;
                    } while (n != i);
                    g->wr32(self + 152, (g->rd32(self + 152) & 0xfffffffbu) | ((uint32_t)(i == n) << 2));
                }
            }
        }
        en = (g->rd32(self + 152) & 4) ? -1 : 0;
    }
    msg(g->rd32(self + 80), "setEnabled:", (uint32_t)en, 0);
}

uint32_t RChunkOfType(const RGuest70 *g, uint32_t self, uint32_t typeId, uint32_t category, uint32_t identifier,
                      uint32_t dataClass, uint32_t outRec, RMsg113 msg, RCall8 convert, RCall8 find, RCall8 closeHandle,
                      RCall8 makeData)
{
    uint32_t res = g->rd32(self + 4);
    if (res == 0 || (g->rd32(self + 8) & 0xff) != 0) return 0;
    uint32_t id = msg(identifier, "integerValue", 0, 0);
    if (id == 0) return 0;
    uint32_t t = convert(typeId, 0, 0, 0, 0, 0, 0, 0);
    for (uint32_t i = 0; i < 20; i += 4)
        g->wr32(outRec + i, 0);
    uint32_t st = find(res, t, id & 0xffff, 0, outRec, 0, 0, 0);
    uint32_t bytes = g->rd32(outRec + 12), len = g->rd32(outRec + 16);
    if (st != 0 || bytes == 0) return 0;
    closeHandle(g->rd32(outRec), 0, 0, 0, 0, 0, 0, 0);
    uint32_t obj;
    if (category == 0x52674463) {
        uint32_t d = makeData(bytes, len, 0, 0, 0, 0, 0, 0);
        obj = msg(d, "retain", 0, 0);
    } else {
        uint32_t a = msg(dataClass, "alloc", 0, 0);
        obj = msg(a, "initWithBytesNoCopy:length:freeWhenDone:", bytes, len);
    }
    return msg(obj, "autorelease", 0, 0);
}

#include "RLeaf128.h"

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

uint32_t RFramesWithCategory(const RGuest70 *g, uint32_t self, uint32_t name, uint32_t arrayClass, uint32_t otherFrames,
                             RMsg113 msg)
{
    (void)g;
    uint32_t result = msg(arrayClass, "array", 0, 0);
    uint32_t en = msg(msg(self, "frameItems", 0, 0), "objectEnumerator", 0, 0);
    for (;;) {
        uint32_t item = msg(en, "nextObject", 0, 0);
        if (item == 0) return result;
        uint32_t cat = msg(item, "categoryName", 0, 0);
        int add = (msg(cat, "isEqualToString:", name, 0) & 0xff) != 0;
        if (!add && (msg(name, "isEqualToString:", otherFrames, 0) & 0xff) != 0)
            add = msg(item, "categoryName", 0, 0) == 0;
        if (add) msg(result, "addObject:", item, 0);
    }
}

uint32_t RChunkFileLookup(const RGuest70 *g, uint32_t self, uint32_t typeId, uint32_t identifier, uint32_t scratch,
                          uint32_t managerClass, uint32_t readingClass, RCall8 fmt, RMsg113 msg, RMsg3_127 msg3)
{
    uint32_t name = fmt(identifier, (uint32_t)((int32_t)typeId >> 24), (typeId >> 16) & 0xff, (typeId >> 8) & 0xff,
                        typeId & 0xff, 0, 0, 0);
    if (name == 0) return 0;
    uint32_t url = msg(g->rd32(self + 4), "URLByAppendingPathComponent:isDirectory:", name, 0);
    g->wr8(scratch, 0);
    uint32_t fm = msg(managerClass, "defaultManager", 0, 0);
    uint32_t path = msg(url, "path", 0, 0);
    if ((msg3(fm, "fileExistsAtPath:isDirectory:", path, scratch, 0) & 0xff) == 0) return 0;
    uint32_t obj = msg(msg(readingClass, "alloc", 0, 0), "initWithURL:isDirectory:", url, rb(g, scratch));
    return msg(obj, "autorelease", 0, 0);
}

void RBeginXmlDocument(const RGuest70 *g, uint32_t self, uint32_t writerClass, RAssertFail127 assertFail, RCall8 create,
                       RCall8 newWriter, RCall8 setIndent, RCall8 startDoc, RCall8 thrower, RMsg113 msg)
{
    msg(self, "clear", 0, 0);
    if (g->rd32(self + 4) != 0 || g->rd32(self + 8) != 0) assertFail(self, 0x4d);
    uint32_t buf = create(0, 0, 0, 0, 0, 0, 0, 0);
    g->wr32(self + 4, buf);
    if (buf != 0) {
        uint32_t w = newWriter(buf, 0, 0, 0, 0, 0, 0, 0);
        g->wr32(self + 8, w);
        if (w != 0 && (int32_t)setIndent(w, 1, 0, 0, 0, 0, 0, 0) != -1) {
            int32_t n = (int32_t)startDoc(g->rd32(self + 8), 0, 0, 0, 0, 0, 0, 0);
            if (n != -1) {
                g->wr32(self + 12, g->rd32(self + 12) + (uint32_t)n);
                return;
            }
        }
    }
    thrower(msg(writerClass, "exceptionFromLastError", 0, 0), 0, 0, 0, 0, 0, 0, 0);
}

#include "RLeaf127.h"

static uint32_t rb(const RGuest70 *g, uint32_t a)
{
    return (uint8_t)(g->rd32(a & ~3u) >> ((a & 3u) * 8));
}

uint32_t RLookupChunk(const RGuest70 *g, uint32_t self, uint32_t typeId, uint32_t identifier, uint32_t keyClass,
                      RAssertFail127 assertFail, RMsg113 msg)
{
    if (identifier == 0) assertFail(self, 0xf0);
    uint32_t key = msg(msg(keyClass, "alloc", 0, 0), "initWithType:identifier:", typeId, identifier);
    key = msg(key, "autorelease", 0, 0);
    if (key != 0) return msg(g->rd32(self + 4), "objectForKey:", key, 0);
    return 0;
}

uint32_t REnumerateReadingChunk(const RGuest70 *g, uint32_t self, uint32_t enumerate, RAssertFail127 assertFail,
                                RMsg113 msg)
{
    if (rb(g, self + 8) == 0) assertFail(self, 0x88);
    if (enumerate == 0) return 0;
    return msg(msg(self, "class", 0, 0), "enumerateChunksAtURL:processor:", g->rd32(self + 4), enumerate);
}

uint32_t RInitDirectoryReading(const RGuest70 *g, uint32_t self, uint32_t url, RCall8 superInit, RCall8 release,
                               RMsg113 msg)
{
    uint32_t obj = superInit(self, 0, 0, 0, 0, 0, 0, 0);
    if (obj == 0) return 0;
    if (url != 0 && (msg(msg(obj, "class", 0, 0), "validateReadingURL:", url, 0) & 0xff) != 0) {
        g->wr32(obj + 4, msg(url, "copy", 0, 0));
        g->wr32(obj + 8, g->rd32(obj + 8) | 1);
        return obj;
    }
    release(obj, 0, 0, 0, 0, 0, 0, 0);
    return 0;
}

uint32_t RInitDirectoryWriting(const RGuest70 *g, uint32_t self, uint32_t url, uint32_t managerClass, RCall8 superInit,
                               RCall8 release, RCall8 makeDir, RMsg113 msg)
{
    uint32_t obj = superInit(self, 0, 0, 0, 0, 0, 0, 0);
    if (obj == 0) return 0;
    if (url != 0) {
        uint32_t fm = msg(managerClass, "defaultManager", 0, 0);
        uint32_t path = msg(url, "path", 0, 0);
        if ((msg(fm, "fileExistsAtPath:", path, 0) & 0xff) != 0 || (makeDir(fm, url, 0, 0, 0, 0, 0, 0) & 0xff) != 0) {
            g->wr32(obj + 4, msg(url, "copy", 0, 0));
            g->wr32(obj + 8, g->rd32(obj + 8) | 2);
            return obj;
        }
    }
    release(obj, 0, 0, 0, 0, 0, 0, 0);
    return 0;
}

uint32_t RInitSubParser(const RGuest70 *g, uint32_t self, uint32_t root, uint32_t name, uint32_t resource,
                        uint32_t builder, uint32_t arrayClass, RAssertFail127 assertFail, RCall8 release, RMsg113 msg)
{
    if (name == 0) assertFail(self, 0x2b);
    uint32_t obj = msg(self, "init", 0, 0);
    if (obj == 0) return 0;
    if (root == 0 || name == 0 || resource == 0) {
        release(obj, 0, 0, 0, 0, 0, 0, 0);
        return 0;
    }
    g->wr32(obj + 4, msg(resource, "retain", 0, 0));
    g->wr32(obj + 8, builder);
    g->wr32(obj + 12, msg(msg(arrayClass, "alloc", 0, 0), "initWithObjects:", name, 0));
    g->wr32(obj + 0x14, msg(name, "copy", 0, 0));
    g->wr32(obj + 0x18, root);
    return obj;
}

void RSubParserEnded(const RGuest70 *g, uint32_t self, uint32_t serializer, uint32_t xmlParser, uint32_t name,
                     uint32_t name1, uint32_t name2, uint32_t dictClass, RAssertFail127 assertFail,
                     RIndirect116 builderFn, RMsg113 msg, RMsg3_127 msg3)
{
    if (msg(self, "subParserDelegate", 0, 0) != serializer) assertFail(self, 0x18b);
    msg(self, "removeFromElementNameStack:", name, 0);
    if ((msg(name, "isEqualToString:", name1, 0) & 0xff) == 0) {
        if ((msg(name, "isEqualToString:", name2, 0) & 0xff) != 0) {
            uint32_t builder = g->rd32(self + 4);
            builderFn(g->rd32(g->rd32(builder) + 40), builder);
        }
    } else {
        uint32_t dict = msg(self, "restoringDictionary", 0, 0);
        uint32_t top = msg(self, "topElementName", 0, 0);
        if (msg(dict, "objectForKey:", top, 0) == 0) {
            uint32_t fresh = msg(dictClass, "dictionaryWithCapacity:", 0, 0);
            uint32_t d2 = msg(self, "restoringDictionary", 0, 0);
            uint32_t t2 = msg(self, "topElementName", 0, 0);
            msg3(d2, "setObject:forKey:", fresh, t2, 0);
        }
    }
    msg(xmlParser, "setDelegate:", self, 0);
    msg(self, "setSubParserDelegate:", 0, 0);
}

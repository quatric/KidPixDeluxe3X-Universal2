#include "RLeaf201.h"
#include <string.h>

uint32_t RProgressIndicatorInit(const RGuest70 *g, uint32_t obj, uint32_t bundleCls, uint32_t imageCls,
                                uint32_t resName, RMsg113 msg, void (*size)(uint32_t img, uint32_t *w, uint32_t *h))
{
    if (obj == 0) return 0;
    uint32_t cls = msg(obj, "class", 0, 0);
    uint32_t bundle = msg(bundleCls, "bundleForClass:", cls, 0);
    uint32_t path = msg(bundle, "pathForImageResource:", resName, 0);
    if (path == 0) {
        g->wr32(obj + 0x54, 0);
        return obj;
    }
    uint32_t img = msg(msg(imageCls, "alloc", 0, 0), "initWithContentsOfFile:", path, 0);
    msg(img, "setName:", resName, 0);
    g->wr32(obj + 0x54, img);
    if (img != 0) {
        uint32_t w, h;
        size(img, &w, &h);
        msg(obj, "setFrameSize:", w, h);
        size(g->rd32(obj + 0x54), &w, &h);
        g->wr32(obj + 0x58, w);
        g->wr32(obj + 0x5c, h);
        float fw, fh;
        memcpy(&fw, &w, 4);
        memcpy(&fh, &h, 4);
        g->wr32(obj + 0x64, (uint32_t)(int32_t)(fw / fh));
    }
    return obj;
}

void RInstallEditKeyFilter(const RGuest70 *g, uint32_t control, uint16_t flags, uint32_t filter, uint8_t b4,
                           uint32_t p5, uint32_t userData, int32_t userCount, uint8_t b8, uint32_t p9, uint32_t p10,
                           uint32_t rec, uint32_t handlerFn, uint32_t eventSpec, RCall8 setProp, RCall8 getTarget,
                           RCall8 install, void (*fail)(uint32_t line, const char *expr))
{
    if (control == 0)
        fail(0x1e7, "inControl != NULL");
    else if (filter == 0)
        fail(0x1e8, "inKeyFilterProc != NULL");
    g->wr32(rec, control);
    g->wr32(rec + 4, flags);
    g->wr32(rec + 8, filter);
    g->wr32(rec + 12, ((uint32_t)b8 << 8) | b4);
    g->wr32(rec + 16, p5);
    g->wr32(rec + 20, p9);
    g->wr32(rec + 24, p10);
    setProp(control, 0x454b4663, 0x454b4669, 0x1c, rec, 0, 0, 0);
    if (userData != 0 && userCount > 0)
        setProp(control, 0x454b4663, 0x454b4664, (uint32_t)userCount, userData, 0, 0, 0);
    uint32_t tgt = getTarget(control, 0, 0, 0, 0, 0, 0, 0);
    install(tgt, handlerFn, 6, eventSpec, control, 0, 0, 0);
}

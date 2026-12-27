#include "RLeaf174.h"
#include <string.h>

static float bitsf(uint32_t u)
{
    float f;
    memcpy(&f, &u, 4);
    return f;
}
static uint32_t fbits(float f)
{
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}

void RSlideShowWindowDidLoad(const RGuest70 *g, uint32_t self, uint32_t scratch, RMsg113 msg, RCall8 levelFor,
                             RCall8 frame, RCall8 setOrigin)
{
    msg(self, "super windowDidLoad", 0, 0);
    uint32_t win = msg(self, "window", 0, 0);
    msg(win, "setLevel:", levelFor(5, 0, 0, 0, 0, 0, 0, 0), 0);
    if ((uint8_t)msg(win, "isVisible", 0, 0) == 0) {
        msg(win, "setExcludedFromWindowsMenu:", 1, 0);
        msg(win, "setOpaque:", 0, 0);
        msg(win, "setBackgroundColor:", msg(0, "clearColor", 0, 0), 0);
        msg(win, "update", 0, 0);
        uint32_t cell = msg(g->rd32(self + 80), "cell", 0, 0);
        msg(cell, "setDisabledImage:", msg(0, "imageNamed:", 0, 0), 0);
        cell = msg(g->rd32(self + 88), "cell", 0, 0);
        msg(cell, "setDisabledImage:", msg(0, "imageNamed:", 1, 0), 0);
    }
    frame(scratch, win, 0, 0, 0, 0, 0, 0);
    float fx = bitsf(g->rd32(scratch)), fy = bitsf(g->rd32(scratch + 4));
    float fw = bitsf(g->rd32(scratch + 8)), fh = bitsf(g->rd32(scratch + 12));
    if (!(fw <= 0.0f || fh <= 0.0f)) {
        float cw = bitsf(g->rd32(self + 56 + 8)), ch = bitsf(g->rd32(self + 56 + 12));
        if (cw <= 0.0f || ch <= 0.0f) {
            g->wr32(self + 56, fbits(fx));
            g->wr32(self + 60, fbits(fy));
            g->wr32(self + 64, fbits(fw));
            g->wr32(self + 68, fbits(fh));
        }
        float cx = bitsf(g->rd32(self + 56)), cy = bitsf(g->rd32(self + 60));
        cw = bitsf(g->rd32(self + 64));
        ch = bitsf(g->rd32(self + 68));
        setOrigin(win, fbits((cw - fw) * 0.5f + cx), fbits((ch - fh) * 0.125f + cy), 0, 0, 0, 0, 0);
        g->wr32(self + 76, 0);
    }
}

void RSetFileCatalogWords(const RGuest70 *g, uint32_t self, uint32_t p2, uint32_t p3, uint32_t scratch,
                          uint32_t statBuf, RCall8 statF, RCall8 errnoF, RCall8 setErrno, RCall8 lastError, RCall8 mode,
                          RCall8 refOf, RCall8 resolve, RCall8 get, RCall8 set, RCall8 report)
{
    uint32_t code;
    uint32_t obj = g->rd32(self);
    if (obj == 0 || g->rd32(obj + 4) == 0) {
        code = 0x2843;
    } else {
        for (;;) {
            if (statF(g->rd32(obj + 4), statBuf, 0, 0, 0, 0, 0, 0) == 0) break;
            if (errnoF(0, 0, 0, 0, 0, 0, 0, 0) != 4) {
                report(lastError(0, 0, 0, 0, 0, 0, 0, 0), 0, 0, 0, 0, 0, 0, 0);
                return;
            }
            obj = g->rd32(self);
        }
        if ((mode(statBuf, 0, 0, 0, 0, 0, 0, 0) & 0xf000) == 0x4000) {
            setErrno(0x15, 0, 0, 0, 0, 0, 0, 0);
            code = lastError(0, 0, 0, 0, 0, 0, 0, 0);
        } else {
            uint32_t ref = refOf(statBuf, 0, 0, 0, 0, 0, 0, 0);
            if (resolve(self, ref, 0, 0, 0, 0, 0, 0) != 0) return;
            for (uint32_t i = 0; i < 0x90; i += 4)
                g->wr32(scratch + i, 0);
            code = 0x2846;
            if ((int16_t)get(ref, 0x800, scratch, 0, 0, 0, 0, 0) == 0) {
                g->wr32(scratch + 0x48, p2);
                g->wr32(scratch + 0x4c, p3);
                if ((int16_t)set(ref, 0x800, scratch, 0, 0, 0, 0, 0) == 0) code = 0;
            }
        }
    }
    report(code, 0, 0, 0, 0, 0, 0, 0);
}

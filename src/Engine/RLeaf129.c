#include "RLeaf129.h"
#include <math.h>

uint32_t RRoundedRectPath(uint32_t self, float x, float y, float w, float h, float radius, RArc129 arc, RMsg113 msg)
{
    float r = (float)fmin((double)radius, (double)(float)fmin((double)w, (double)h) * 0.5);
    float right = (w + x) - r, bottom = (h + y) - r;
    uint32_t path = msg(self, "bezierPath", 0, 0);
    arc(path, r + x, r + y, r, 180.0f, 270.0f);
    arc(path, right, r + y, r, 270.0f, 360.0f);
    arc(path, right, bottom, r, 0.0f, 90.0f);
    arc(path, r + x, bottom, r, 90.0f, 180.0f);
    msg(path, "closePath", 0, 0);
    return path;
}

void RUploadProgress(const RGuest70 *g, uint32_t self, uint64_t delivered, uint64_t total, uint32_t bundleClass,
                     uint32_t keyPublishing, uint32_t emptyString, RSetDouble129 setMax, RSetDouble129 setValue,
                     RMsg113 msg, RMsg3_127 msg3)
{
    uint32_t ind = g->rd32(self + 88);
    msg(ind, "setIndeterminate:", 0, 0);
    setMax(ind, (double)total);
    setValue(ind, (double)delivered);
    if (delivered != total) return;
    uint32_t bundle = msg(bundleClass, "mainBundle", 0, 0);
    uint32_t str = msg3(bundle, "localizedStringForKey:value:table:", keyPublishing, emptyString, 0);
    if (str != 0) msg(g->rd32(self + 92), "setStringValue:", str, 0);
    msg(ind, "setIndeterminate:", 1, 0);
    msg(ind, "startAnimation:", self, 0);
}

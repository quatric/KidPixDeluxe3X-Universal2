#include "RLeaf179.h"
#include <math.h>
#include <string.h>

void RPrintColorBox(uint32_t p1, uint32_t out, const char *text, uint32_t width, RPuts178 puts, RPutNum178 putNum,
                    RCall8 color, RCall8 endl)
{
    if (text != 0) puts(out, text);
    puts(out, "{width = ");
    putNum(out, width);
    puts(out, ", color = {");
    color(out, p1 + 24, 0, 0, 0, 0, 0, 0);
    puts(out, "}");
    if (text != 0) endl(out, 0, 0, 0, 0, 0, 0, 0);
}

void RPrintRemoveAction(uint32_t p1, uint32_t out, const char *text, int hasId, uint32_t identifier, uint32_t depth,
                        RPuts178 puts, RPutNum178 putNum, RCall8 dump, RCall8 endl)
{
    if (text != 0) puts(out, text);
    puts(out, "Remove Object Action: ");
    dump(p1, out, 0, 0, 0, 0, 0, 0);
    if (hasId) {
        puts(out, ", object identifier = ");
        putNum(out, identifier);
    }
    puts(out, ", depth = ");
    putNum(out, depth);
    if (text != 0) endl(out, 0, 0, 0, 0, 0, 0, 0);
}

uint32_t RReadFloatProperty(const RGuest70 *g, uint32_t self, uint32_t p2, int32_t mode, uint32_t p4, uint32_t out,
                            RVcall75 vcall, RCall8 conv, RDouble2_118 lookup)
{
    if (mode == 3) return vcall(self, 0x4c, p2, 3, p4, out, 0);
    uint32_t t = conv(self, (uint32_t)mode, p4, 0, 0, 0, 0, 0);
    float f = (float)lookup(t, p2);
    uint32_t u;
    memcpy(&u, &f, 4);
    g->wr32(out, u);
    return 0;
}

void RSetTimeIntervalField(uint32_t field, double interval, RMsg113 msg)
{
    uint32_t dc = msg(msg(0, "NSDateComponents alloc", 0, 0), "init", 0, 0);
    if (dc == 0) return;
    msg(dc, "setSecond:", (uint32_t)(int32_t)floor(interval), 0);
    uint32_t cal = msg(0, "currentCalendar", 0, 0);
    uint32_t date = msg(cal, "dateFromComponents:", dc, 0);
    if (date != 0) msg(field, "setObjectValue:", date, 0);
    msg(dc, "release", 0, 0);
}

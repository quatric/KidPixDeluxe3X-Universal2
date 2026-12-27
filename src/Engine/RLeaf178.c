#include "RLeaf178.h"

int32_t RRecordIndex(int32_t diff)
{
    return (int32_t)((uint32_t)(diff >> 4) * (uint32_t)-0x33333333 + 2u);
}

void RForwardCorruptedFont(const RGuest70 *g, uint32_t self, uint32_t delegateOff, uint32_t name, RVcall75 vcall)
{
    vcall(g->rd32(self + delegateOff), 8, name, 0, 0, 0, 0);
}

uint32_t RForwardLowWord(uint32_t a, uint32_t b, RCall8 callee)
{
    return callee(a, b, 0, 0, 0, 0, 0, 0);
}

void RPrintDumpLine(uint32_t p1, uint32_t out, const char *text, RPuts178 puts, RCall8 dump, RCall8 endl)
{
    if (text != 0) {
        puts(out, text);
        dump(p1, out, 0, 0, 0, 0, 0, 0);
        endl(out, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    dump(p1, out, 0, 0, 0, 0, 0, 0);
}

void RPrintObjectTag(uint32_t p1, uint32_t out, const char *text, uint32_t identifier, RPuts178 puts, RPutNum178 putNum,
                     RCall8 dump, RCall8 endl)
{
    if (text != 0) puts(out, text);
    puts(out, "Object tag: ");
    dump(p1, out, 0, 0, 0, 0, 0, 0);
    puts(out, ",\tidentifier = ");
    putNum(out, identifier);
    if (text != 0) endl(out, 0, 0, 0, 0, 0, 0, 0);
}

uint32_t RCallSlot14(const RGuest70 *g, uint32_t p1, uint32_t p2, RVcall75 vcall)
{
    (void)g;
    vcall(p2, 0x14, p1, p2, 0, 0, 0);
    return p1;
}

uint32_t RCallSlot14Inner(const RGuest70 *g, uint32_t p1, uint32_t p2, RVcall75 vcall)
{
    return RCallSlot14(g, p1, p2 + 0xc, vcall);
}

#ifndef RLEAF178_H
#define RLEAF178_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-seventy-eighth batch: small forwarders, a record index helper and two debug stream printers. */

typedef void (*RPuts178)(uint32_t out, const char *text);
typedef void (*RPutNum178)(uint32_t out, uint32_t value);

/* FUN_000968de: (diff >> 4, arithmetic) * -0x33333333 + 2 (the exact division of a record span by 20 bytes plus two, in
 * 32-bit wraparound). */
int32_t RRecordIndex(int32_t diff);
/* FUN_001789a3 (RFontImageConsumer corruptedFontWithName:): forwards to slot 8 of the delegate object (word self +
 * delegateOff, vtable word +0): vcall(delegate, 8, name, 0, 0, 0, 0). */
void RForwardCorruptedFont(const RGuest70 *g, uint32_t self, uint32_t delegateOff, uint32_t name, RVcall75 vcall);
/* FUN_000c8ad4 / FUN_0026f51e: return the low word of the wrapped callee (FUN_000c8a20 / FUN_0026f492) called with the
 * same two arguments. */
uint32_t RForwardLowWord(uint32_t a, uint32_t b, RCall8 callee);
/* FUN_001d9950: a non-null text is written to the stream, dump(p1, out, text) follows and the line ends (endl(out)); a
 * null text only calls dump(p1, out, text). */
void RPrintDumpLine(uint32_t p1, uint32_t out, const char *text, RPuts178 puts, RCall8 dump, RCall8 endl);
/* FUN_001dbd78: text (when non-null), "Object tag: ", dump(p1, out, 0), ",\tidentifier = ", the number, and a line end
 * when text was given. */
void RPrintObjectTag(uint32_t p1, uint32_t out, const char *text, uint32_t identifier, RPuts178 puts, RPutNum178 putNum,
                     RCall8 dump, RCall8 endl);
/* FUN_00237532: slot 0x14 of the vtable of word p2 is called with (p1, p2); returns p1. FUN_00238a1c: returns p1 after
 * calling that on p2 + 0xc (the 0x88-byte by-value argument block is only copied). */
uint32_t RCallSlot14(const RGuest70 *g, uint32_t p1, uint32_t p2, RVcall75 vcall);
uint32_t RCallSlot14Inner(const RGuest70 *g, uint32_t p1, uint32_t p2, RVcall75 vcall);
#endif

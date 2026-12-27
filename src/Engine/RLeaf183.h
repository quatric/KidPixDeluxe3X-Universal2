#ifndef RLEAF183_H
#define RLEAF183_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"

/* Hundred-and-eighty-third batch: an animation element start dispatcher, a guarded record reader and a six-slot
 * position update. */

/* FUN_001dd47b (KPPathAnimationSubParserDelegate parser:didStartElement:attributes:): when the top element name equals
 * constant 0 and the started element equals constant 1, builder slot 0x2c is called; otherwise a started element equal
 * to constant 0 calls builder slot 0x30 (the builder is the word at self + builderOff; the compare is msg(name,
 * "isEqualToString:", constant index)). */
void RAnimStartElement(const RGuest70 *g, uint32_t self, uint32_t builderOff, uint32_t element, RMsg113 msg,
                       RVcall75 vcall);
/* FUN_0023850c: a closed stream (vcall slot 0x18 false) reports 0x286f and returns -1 / -1 (lo, hi); otherwise the
 * 0x88-byte argument block (p2, p3, zeros) is handed to read(scratch, p1 + 4), report(0) is made and the call returns
 * (p2, p3) unchanged. */
uint64_t RGuardedRecordRead(uint32_t p1, uint32_t p2, uint32_t p3, RVcall75 vcall, RCall8 read, RCall8 report);
/* FUN_00066fa6: a = vcall(self, 0xb8), pt = vcall(self, 0xb8), step = vcall(self, 0xd4) (shorts); when short word self
 * + 0x124 is set, off = vcall(self, 0xd8) and the low half of pt becomes low - (((high - a) / (step * 2)) - off) in
 * shorts; then every non-null word of the six slots at self + 0x98 gets apply(slot, scratch [= pt]). */
void RUpdateSixSlots(const RGuest70 *g, uint32_t self, uint32_t scratch, RVcall75 vcall, RCall8 apply);
#endif

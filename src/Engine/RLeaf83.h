#ifndef RLEAF83_H
#define RLEAF83_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Eighty-third batch: teardown and forwarding helpers of the 0xc0000-0x102000 window classes. Callees are RCall8;
 * virtual calls use RVcall75; globals are guest addresses. */

/* FUN_000c2d78: when word +0x48 is set: a(); free the word, clear it and the short +0x4c. */
void RFreeBlock48(const RGuest70 *g, uint32_t obj, RCall8 a, RCall8 free_);
/* FUN_000c6358: word +0x24c = -1; array-delete word +0x208 when set and clear it. */
void RResetArray208(const RGuest70 *g, uint32_t obj, RCall8 arrdel);
/* FUN_000cda04: call(a, b, c, word(s != 0 ? pb : pa)). */
void RCallWithGlobalPick(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t c, int16_t s, uint32_t pa, uint32_t pb,
                         RCall8 call);
/* FUN_000c61e6 (vptr 0x34bc80): store vptr; array-delete word 7 and clear it when set; sub(obj + 0xc); base(). */
void RDtorSubArray(const RGuest70 *g, uint32_t obj, RCall8 arrdel, RCall8 sub, RCall8 base);
/* FUN_000c30e0 / FUN_000c3134 (vptr 0x34baa8): store vptr; a(obj) when short +0x64 is set; clear word +0x60; b(obj);
 * c() when non-NULL (FUN_000c30e0 only). */
void RDtorGated(const RGuest70 *g, uint32_t obj, RCall8 a, RCall8 b, RCall8 c);
/* FUN_000d1220: a(word +200, (short +0x62 + short +0x66) << 16 | (short +0x60 + short +100) & 0xffff); b(). */
void RForwardSummedPoint(const RGuest70 *g, uint32_t obj, RCall8 a, RCall8 b);
/* FUN_000e5226: when word +0x54 is set and i = get(obj) has word i + 0x48: call(). */
void RCallIfLinked(const RGuest70 *g, uint32_t obj, RCall8 get, RCall8 call);
/* FUN_000e841a / FUN_000e8454: when i = get(obj) has w = word i + 0x48: call(w, extra); returns 0. */
uint32_t RCallLinkedExtra(const RGuest70 *g, uint32_t obj, uint32_t extra, RCall8 get, RCall8 call);
/* FUN_000ed8e8: short +0xb4 == 0x4653 ? new 0x23c ctor(p, obj + 0x34, 0) : other(). */
uint32_t RNewOrOther(const RGuest70 *g, uint32_t obj, RCall8 alloc, RCall8 ctor, RCall8 other);
/* FUN_000ee4b0: when word +0xcc is set: a(p, 0); when s: global = 1, b(obj, 0), global = 0. */
void RResetThenRedraw(const RGuest70 *g, uint32_t obj, int16_t s, uint32_t global, RCall8 a, RCall8 b);
/* FUN_000f38da: a(obj); then slot 0x24 of the word at +0xac. */
void RThenPaneSlot24(const RGuest70 *g, uint32_t obj, RCall8 a, RVcall75 vc);
/* FUN_000f8b62: when word +0xac is set: slot 0x10(s) then slot 0x3c(s, 1). */
void RPaneSelect(const RGuest70 *g, uint32_t obj, int16_t s, RVcall75 vc);
/* FUN_00101628 (vptr 0x34d888): store vptr; delete word 0x10 when set; base(obj); delete(obj). */
void RDtorDeleteMember(const RGuest70 *g, uint32_t obj, RCall8 delete_, RCall8 base);
/* FUN_000c6bf2: f(p, get(global), 4); returns p. */
uint32_t RInitWithApp(uint32_t p, uint32_t global, RCall8 get, RCall8 f);
/* FUN_000c8d88: f(get(global), word +4, s). */
void RForwardWithApp(const RGuest70 *g, uint32_t obj, uint32_t s, uint32_t global, RCall8 get, RCall8 f);
/* FUN_000c888e: a(word +0x10, word +0x14, handler, 0); b(). */
void RRegisterHandler(const RGuest70 *g, uint32_t obj, uint32_t handler, RCall8 a, RCall8 b);
/* FUN_000e2caa: call(0x37a618). */
void RCallFixedGlobal(RCall8 call);
#endif

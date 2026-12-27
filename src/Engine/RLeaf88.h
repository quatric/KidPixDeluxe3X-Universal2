#ifndef RLEAF88_H
#define RLEAF88_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Eighty-eighth batch: audio and window class constructors, guarded callbacks and message forwarders. Callees are
 * RCall8, virtual calls RVcall75 (slot = byte offset). "vt" / "pt" are guest addresses of imported symbols (the
 * constructors store vt plus an offset); "scratch", "argaddr" and "cb" are guest addresses of locals, incoming stack
 * arguments and callback functions the decompile passes by address. */

/* FUN_001d64f8: when the word +0x18 is set: cb(word +0x1c, word +0, word +4). */
void RCallStoredCallback(const RGuest70 *g, uint32_t p, RCall8 cb);
/* FUN_001f6420: f(p, word +8, byte +0x1c); h(p, word +0xc); k(p, word at the global). */
void RApplyThreeSettings(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 h, RCall8 k);
/* FUN_00204b38: base(p, b); vptr = vt + 8; word +0x54 = c. */
void RCtorWithWord54(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t vt, RCall8 base);
/* FUN_0020593a: a(p + 0x2c); b(p + 0x84, argaddr); c(p + 0x2c, word +0x98 != 0). FUN_002061e8: the same with 1. */
void RResetAndApply88(const RGuest70 *g, uint32_t p, uint32_t argaddr, RCall8 a, RCall8 b, RCall8 c);
void RResetAndApplyOne(uint32_t p, uint32_t argaddr, RCall8 a, RCall8 b, RCall8 c);
/* FUN_0020f34c: base(p + 4, b, c); vptr = vt + 0xc; word +4 = vt + 0x44. */
void RCtorEmbeddedBase(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t vt, RCall8 base);
/* FUN_00211c8a, FUN_00211d94: vptr = vt1 + 8; vptr = vt2 + 8; word +4 = b. */
void RCtorChainedVptr(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t vt1, uint32_t vt2);
/* FUN_0021431a: slot 0x8c(q). FUN_002167bc: slot 0xc(q). */
void RSlotOfSecond(uint32_t q, uint32_t slot, RVcall75 vc);
/* FUN_001f49d4: base(p, a, b, c, d, 0); vptr = vt + 8; word +8 = vt + 0xec. */
void RCtorTwoVptrs(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t vt,
                   RCall8 base);
/* FUN_00269111: when d is set: f(a, b, s, d); then h(). */
void RForwardIfSetThen(uint32_t a, uint32_t b, int16_t s, uint32_t d, RCall8 f, RCall8 h);
/* FUN_0026965c (index 0x43, 0x1a0), FUN_0026e9a8 (0x5b, 0x160), FUN_0026eae2 (0x5b, 0x164): vptr = vt + 0xc; word at
 * index * 4 = vt + off; f(p, pt + 4); h(). */
void RCtorTwoVptrsThen(const RGuest70 *g, uint32_t p, uint32_t index, uint32_t off, uint32_t vt, uint32_t pt, RCall8 f,
                       RCall8 h);
/* FUN_0000b808: f(). */
void RCallGlobalFunction(RCall8 f);
/* FUN_000a2932: f(scratch, c, d, s, e); h(word +0x268, b, scratch, 1). */
void RBuildThenForward(const RGuest70 *g, uint32_t obj, uint32_t b, uint32_t c, uint32_t d, int16_t s, uint32_t e,
                       uint32_t scratch, RCall8 f, RCall8 h);
/* FUN_000a38c0: f(obj, x, y, z); a(obj); word +0x268 = obj + 0x30; word +0x26c = obj + 0x14c; h(word +0x268 + 4, x, y,
 * z, 0, 1). */
void RInitPortRects(const RGuest70 *g, uint32_t obj, int16_t x, int16_t y, int16_t z, RCall8 f, RCall8 a, RCall8 h);
/* FUN_00140f1d: f(scratch, a, c, b, d, s5, s6, b7); h(scratch). */
void RBuildThenUse(uint32_t a, uint32_t b, uint32_t c, uint32_t d, int16_t s5, int16_t s6, uint8_t b7, uint32_t scratch,
                   RCall8 f, RCall8 h);
/* FUN_0019ba1f: u = f(a); returns the byte of h(argaddr, u). */
uint8_t RResultToByteCall(uint32_t a, uint32_t argaddr, RCall8 f, RCall8 h);
/* FUN_001c19d4: f(p, (word q+4 - word q) >> 4, q); word p+4 = h(word q, word q+4, word p, q). */
void RSizeThenFill(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 h);
/* FUN_00205f0e: a(p); b(p + 0x58); b(p + 0x94); byte +0xd0 = 0; c(p + 0xd4, name). */
void RCtorBufferManager(const RGuest70 *g, uint32_t p, uint32_t name, RCall8 a, RCall8 b, RCall8 c);
/* FUN_00214baa: hide(word +0xc); when word +0x4c is set: remove(it) and clear it. */
void RHideAndKillTimer(const RGuest70 *g, uint32_t p, RCall8 hide, RCall8 remove);
/* FUN_00222e09: i = f(); h(a, i + 8); k(). */
void RAdvanceThenCall(uint32_t a, RCall8 f, RCall8 h, RCall8 k);
/* FUN_00098548: f(word +8, word +4, name1, p + 0x28, 0x200, 0); f(..., name2, p + 0x228, 0x200, 0); a(p); b(p,
 * 0xffff8003). */
void RLoadLibraryDirs(const RGuest70 *g, uint32_t p, uint32_t name1, uint32_t name2, RCall8 f, RCall8 a, RCall8 b);
/* FUN_000f9ad8 (code 0x44ef, slot 0x68), FUN_0011e660 (code 0x544f7574, slot 0x60 when short +0x48): slot(p) when the
 * word q + 8 matches. */
void RSlotOnCode(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t code, uint32_t slot, RVcall75 vc);
void RSlotOnCodeIfShort(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t code, uint32_t slot, RVcall75 vc);
/* FUN_0011a3e6: slot 0x24(p) when the short +0x2f4 is non-zero. */
void RSlot24IfShort2f4(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_0014d2c8: vptr = 0x355b28; f(word +4) when set; word +4 = 0; vptr = 0x355b68. */
void RDtorFreeMember(const RGuest70 *g, uint32_t p, RCall8 f);
/* FUN_00169128: a(p); when word +0x48 != word +0x4c: h(b, n), k(word +0x48, word +0x4c, b, cb, 0), n = ((end - begin)
 * >> 3) * -0x55555555. */
void RSortRecords(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t cb, RCall8 a, RCall8 h, RCall8 k);
/* FUN_000b74aa: f(scratch, a); u = h(word at global, global, scratch); k(scratch); returns u. */
uint32_t RLookupWithTemp(const RGuest70 *g, uint32_t a, uint32_t global, uint32_t scratch, RCall8 f, RCall8 h,
                         RCall8 k);
/* FUN_0002bd54: s = f(p, x, y, z); a(p, e); slot 0x7c(p, short +0x6e); slot 0x30(p + 0x48, 0x24); returns s. */
int RSetupThenSlots(const RGuest70 *g, uint32_t p, int16_t x, int16_t y, int16_t z, uint32_t e, RCall8 f, RCall8 a,
                    RVcall75 vc);
/* FUN_000244d2: when byte q + 0x34 is set: lock(q + 0x38); destroy(q + 0x38); join(word q + 100, 0). */
void RJoinWorker(const RGuest70 *g, uint32_t q, RCall8 lock, RCall8 destroy, RCall8 join);
/* FUN_001faa7a: word +0xf4 = b; f(word +0xf0, p + (word at vptr - 0xc) + 100, word +0xf4). */
void RSetAndForwardVbase(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f);
/* FUN_00213f82: f(word p, p, cb); h(). */
void RForwardSelfCallback(const RGuest70 *g, uint32_t p, uint32_t cb, RCall8 f, RCall8 h);
/* FUN_0021af91, FUN_0021afad: f((ushort)c). */
void RCallWithShortArg(uint16_t c, RCall8 f);
/* FUN_001f4b08: f(b). */
void RCallWithSecond(uint32_t a, uint32_t b, RCall8 f);
/* FUN_001ff0fe: the double (as bits) at the global = d; f(). */
void RStoreDoubleThen(const RGuest70 *g, uint32_t global, uint64_t bits, RCall8 f);
#endif

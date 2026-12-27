#ifndef RLEAF92_H
#define RLEAF92_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Ninety-second batch: lazy singletons, linked-list walkers, callback installers and status helpers. Callees are
 * RCall8, virtual calls RVcall75 (RVcall8 for six arguments); slot = byte offset, the object is the self argument.
 * Globals are guest addresses; function addresses the decompile stores are passed as constants. */
typedef uint32_t (*RVcall8)(uint32_t self, uint32_t slot, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e,
                            uint32_t f);

/* FUN_0025677a, FUN_0025fbc6: with r = word q + 0x18 set: slot 0x24(p, r[0] .. r[5]); returns 0. */
uint32_t RSlot24WithRecord(const RGuest70 *g, uint32_t p, uint32_t q, RVcall8 vc);
/* FUN_00207b4a: slot 0xc(p) when (char)f(p) is non-zero. FUN_002050d0 (RLeaf91) is the two-argument form. */
void RSlotCIfTrue(uint32_t p, RCall8 f, RVcall75 vc);
/* FUN_00207ee8: u = f(p); r = h(word p, 0, b, c, d); i = k(word p, 0); m(i + 0x5c, u); word +0x20 += d; returns r. */
uint32_t RWriteAndAdvance(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, RCall8 f, RCall8 h,
                          RCall8 k, RCall8 m);
/* FUN_00214224 (slot 0x10 of word i + 0xc), FUN_0026ca88 (slot 0x1c of i): when the word at holder is 0: i = f(); the
 * word = i; the slot call; returns the word. */
uint32_t RLazySingletonWithSlot(const RGuest70 *g, uint32_t holder, uint32_t objOff, uint32_t slot, RCall8 f,
                                RVcall75 vc);
/* FUN_00216146, FUN_00216202: i = f(p, b, c); when i is 0 or -0x2692: i = slot 0x10(p + 100, 0, 0xbff00000); when that
 * is 0: i = -0x2692; returns i. */
int RRetryWithSlot10(uint32_t p, uint32_t b, uint32_t c, RCall8 f, RVcall75 vc);
/* FUN_002217f2: f(p, b); short +0x58 = short +0x54 != 0; when short +0x56: clear it, slot 0x140(p). */
void RSyncFlagThenClear(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RVcall75 vc);
/* FUN_00224576: v = f(a, 0); returns 0 or h(v, 0) with v freed afterwards. */
uint32_t RTakeConvertRelease(uint32_t a, RCall8 f, RCall8 h, RCall8 release);
/* FUN_0023d8f2: a(p, p + 0x68); b(p); words +0x10c, +0x110, +0x114 = 0; c(p); when word +0x90: cb(p + 0x90, 0x3be, word
 * +0x94, 0, 0). */
void RResetAndNotify(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b, RCall8 c, RCall8 cb);
/* FUN_0023ea3d: when the byte at flag is 0: f() unless word +0x44 is set; else the flag = 0. */
void RFlagOrCall(const RGuest70 *g, uint32_t p, uint32_t flag, RCall8 f);
/* FUN_0024ef9a: word +4 = 0; when short +0x14: i = slot 0x10(p, word +0x10, 1, p + 0x16), short +0x14 = 0 when i is 0;
 * returns word +4. */
uint32_t RRefreshRead(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_0025a762: i = f(p, b, word (word (word +0x28) + 4) + 2, 0); when 0: i = h(b, short +0x14); when 0: k(b, word
 * (word +0x28) + 4, word word +0x28). */
void RWriteRecordIfOk(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 h, RCall8 k);
/* FUN_0000f1ae: when the short at global is 0 and f() is non-zero: a(); exit(1). */
void RExitWhenFatal(const RGuest70 *g, uint32_t global, RCall8 f, RCall8 a, RCall8 ex);
/* FUN_00030862: when 0 <= s < count (count = (word +0x24c - word +0x248) >> 2): f(p + 0x248, word +0x248 + s * 4);
 * short +0x68 -= 1; slot 0x24(p). */
void RRemoveAtIndex(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RVcall75 vc);
/* FUN_00045008: when still(): slot 0x98(p, 0, get(global)); short +0x56 = 0; f(). */
void RSlot98WhileDown(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 still, RCall8 get, RVcall75 vc, RCall8 f);
/* FUN_0004ccf6: when the short at get(global) + 0x236 is 0: get(global); f(). */
void RGuardedAppCall(const RGuest70 *g, uint32_t global, RCall8 get, RCall8 f);
/* FUN_00073634: word +4 = 0; for each pointer in [word +0x50, word +0x54): when the short at it + 0x180 is set: f(it +
 * 0x180). */
void RResetEachChild(const RGuest70 *g, uint32_t p, RCall8 f);
/* FUN_00077610: for the commands 0x690001 and 0xf70001: slot 0x10(slot 0x30(get(global)), command, b, 1). */
void RSendTwoCommands(uint32_t b, uint32_t global, RCall8 get, RVcall75 vc);
/* FUN_00082234: f(word +100, 0); f(word +0x70, 0) when set; slot 0x1c(p) when short +0x214 is set. */
void RRestoreAndSlot1c(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc);
/* FUN_0008bb26: slot 4 of word +0x198 when set and clear it; f(p, p + 0x1a0), f(p, p + 0x1a4), f(p, p + 0x1a8). */
void RDestroyMemberAndPlugins(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc);
/* FUN_000909f6 (offsets 0xa3c, 0xa38, 0xa40), FUN_000cbb90 (0x18, 0x14, 0x1c): for each offset: a(word p + off); h(word
 * (word global) + 0x4e, b, 0); then a(). */
void RApplyThreeTargets(const RGuest70 *g, uint32_t p, uint32_t o1, uint32_t o2, uint32_t o3, uint32_t b,
                        uint32_t global, RCall8 a, RCall8 h);
/* FUN_000923e6: s == 0: u = f(p); h(p, name1, name2, p + 0xc, 0x80000000, 0x7fffffff); else u = k(0x371818, name1,
 * name2, p + 0xc, ...); returns u. */
uint32_t RReadOrWriteCount(uint32_t p, int16_t s, uint32_t name1, uint32_t name2, RCall8 f, RCall8 h, RCall8 k);
/* FUN_000afb4c: when word +0x28: when f(p, 1) is non-zero: slot 0x18(p, b), word +0x28 = 0; returns the short slot
 * 0x10(p). */
int RReleaseThenQuery(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RVcall75 vc);
/* FUN_000b03e0: 1 when short +0x2e is set; else i = f(p + 4), h(p + 4, p + 0x20) when i is 0; returns the short i. */
int RInitIfNotSet(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h);
/* FUN_000f5e0e: u = f(p); h(0x467c, 0, 1, 0, 0, 0); slot 0x48(p, 0x47e0); slot 0x4c(p, 0x4718, p + 0xac, 0); short
 * +0x7e = k(0x800000, 0x4672, 0); slot 0x50(p); returns u. */
uint32_t RBuildWindowContents(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RCall8 k, RVcall75 vc);
/* FUN_00119e8c: when the byte at flag is 0: flag = 1, flag = f(); then hook() when b is set and hook is non-zero.
 * FUN_00119f60: the same, returning the hook's byte (0 without one). */
void RHookAfterInit(const RGuest70 *g, uint32_t flag, uint32_t b, uint32_t hook, RCall8 f, RCall8 hookFn);
uint8_t RHookAfterInitResult(const RGuest70 *g, uint32_t flag, uint32_t hook, RCall8 f, RCall8 hookFn);
/* FUN_0011d870: when short +0x58 is 0: slot 0x80 of word +0x114 when set; slot 0x98(p, 0x271d); then f(). */
void RFinishIfIdle(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 f);
/* FUN_00162e69: with a = word at global: when a, p, word a + 0x14 are set and word (word a + 0x48) + 200 is 1: f(word a
 * + 0x14, short p + 0xa0, short p + 0xa2, 8). */
void RForwardPointWhenFront(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f);
/* FUN_0016919a: a(p); i = f(word +0x48, word +0x4c, b, p); returns h() when i != word +0x4c, else 0. FUN_001691ec: -1
 * when i == word +0x4c, else ((i - word +0x48) >> 3) * -0x55555555. */
uint32_t RFindThenReport(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 a, RCall8 f, RCall8 h);
int RFindIndex24(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 a, RCall8 f);
/* FUN_0017e4ac: when s is 0: short +0x34 = 0; slot 0x20 of word +0x10 when set, then clear it. */
void RCloseWhenZero(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc);
/* FUN_0017f3ea: a(); q = f(b, 0); slot 8(q) when set. */
void RAfterThenSlot8(uint32_t b, RCall8 a, RCall8 f, RVcall75 vc);
/* FUN_001814ee: f(p, b, c); byte 0x18 of each of the words +0x4c, +0x50, +0x54 = 1 when set. */
void RForwardThenMarkThree(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f);
/* FUN_0019bf5c: i = word +0x24; j = f(word +0x20, i, fn); returns h() when i != j, else 0. */
uint32_t RSearchThenReport(const RGuest70 *g, uint32_t p, uint32_t fn, RCall8 f, RCall8 h);
/* FUN_001ac980: swaps the shorts +0xc and +0xe of p with the values held by the object at word +8 (+0x46 and +0xfe72)
 * through f, h, k, m. */
void RSwapSelectionState(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RCall8 k, RCall8 m);
/* FUN_001bb132: 9 when word p, c or d is 0, else put(word p, b, 0, d, c) != 0. FUN_001bb240: put(word p, 0x4b494654, 1,
 * c', b') with its two arguments. */
uint8_t RPutFlavor(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, RCall8 put);
uint8_t RPutKidPixFlavor(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 put);
/* FUN_001d7a12: i = f(p, q); when set: slot 4(q, i, c, d); word +0x14 = d; word +0x10 = c; h(). */
void RStartTransferIfFound(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, uint32_t d, RCall8 f, RVcall75 vc,
                           RCall8 h);
/* FUN_001e9bf0: i = ((b + 0x1ff) & ~0x1ff) + word +0x10; when it differs from word +0xc: word +0xc = i; slot 8(p). */
void RRoundUpSize(const RGuest70 *g, uint32_t p, uint32_t b, RVcall75 vc);
/* FUN_001f591a: when q = word +0x58 is set and b != word q + 0xc4: word q + 0xc4 = b; slot 0x28(q). */
void RSetMemberValueNotify(const RGuest70 *g, uint32_t p, uint32_t b, RVcall75 vc);
/* FUN_001f674a: ch = slot 8(p + 0x7c); word +0x24 -= 1; when ch: slot 0xc(p + 0x7c). */
void RDecrementUnlock(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_001f776e: when (char)slot 0x88(vbase) and word +0xc is set: f(word +0xc, p); then h(vbase); k(). */
void RDtorVbaseOwner(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 f, RCall8 h, RCall8 k);
/* FUN_00208fa2: pops the head of the lock-free list at p with compare-and-swap; returns the popped node or 0. */
uint32_t RPopLockFree(const RGuest70 *g, uint32_t p, RCall8 cas);
/* FUN_00214658: unless bits 2 or 3 of the byte +0x60 are set (and only when bit 1 is set: slot 0x68(p)): word +0x60 &=
 * ~0xc; returns 0xffffd96e. */
uint32_t RClearBusyBits(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_0021dc3b: true unless the byte at g1 is 0 and f() > 1 and the word at g2 (or h() when -1) is 1. */
int RNotSingleThreaded(const RGuest70 *g, uint32_t g1, uint32_t g2, RCall8 f, RCall8 h);
/* FUN_0021eebe: lazily mallocs the four-word record at global (all zero) and returns it. */
uint32_t RLazyRecord(const RGuest70 *g, uint32_t global, RCall8 alloc);
/* FUN_0021efaf: while word (f()) + 0xc is non-zero: h(it); then short (f()) + 4 = 0. */
void RDrainRecord(const RGuest70 *g, RCall8 f, RCall8 h);
/* FUN_0021fbee: when the short slot 0xcc(p, 0x20) or (p, 0x10) is non-zero: slot 0xc(p); then f(). */
void RSlotCWhenFlagged(uint32_t p, RVcall75 vc, RCall8 f);
/* FUN_00222194: q = f(a); returns h() when q is NULL; else u = slot 0x2c(q), slot 4(q), u. */
uint32_t RQueryThenRelease(uint32_t a, RCall8 f, RCall8 h, RVcall75 vc);
/* FUN_0022718c: when the short (f() + 0x44) is 0: h(); then decrement it and return the new value. */
int RDecrementDepth(const RGuest70 *g, RCall8 f, RCall8 h);
/* FUN_00241e3b: 0 when f() is non-zero, else the word at err(). */
uint32_t RLastErrorOrZero(const RGuest70 *g, RCall8 f, RCall8 err);
/* FUN_00247998: unless the byte q + 2 is 8: when f(a, 1) is non-zero: beep(); return; then h(). */
void RBeepUnlessBackspace(const RGuest70 *g, uint32_t a, uint32_t q, RCall8 f, RCall8 beep, RCall8 h);
/* FUN_0024c23e: the object (word node + 8) of the first node of the ring at global whose word +0x2c equals a, else 0.
 */
uint32_t RFindInRing(const RGuest70 *g, uint32_t global, uint32_t a);
/* FUN_0025bdda: short +0x18 -= 1; slot 4(p) when it reaches 0. */
void RReleaseOnZeroCount(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_0026663c: *f() = (a == 0 ? 9 : 0x28d5); returns 0xffff. */
uint32_t RSetErrnoReturnMinusOne(const RGuest70 *g, uint32_t a, RCall8 f);
/* FUN_00062d34: s = f(0x2f, 0, 0); i = h(s); word +0x7c = i; word i + 0x5c = 0x80200d; word i + 200 = p; word i + 0x28
 * = 0x62628; word i + 0x1c = 0x637ec. */
void RInstallCallbacksA(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h);
/* FUN_00062d90: copies the word +0x68 of word +0x7c to the words +0x80, +0x88, +0x84, +0x8c; then f(word +0x7c, 0,
 * short (word +0x8c) + 0x38) twice. */
void RShareBackground(const RGuest70 *g, uint32_t p, RCall8 f);
/* FUN_0007652a: when word +0x1c: f(it); short +0x1a = 1; when q = word +0x20: byte q + 0xc0 = 1, word q + 0x28 =
 * 0x7628a, word q + 0x1c = 0x760dc, h(q, 0). */
void RInstallCallbacksB(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h);
/* FUN_000933b6: s = f(0x400031, 0, 0, 0x932bd, 0x934b0, 0x93244); i = h(s); word i + 200 = p; word +0xff88 = i; k(p,
 * 1); m(p, b, c, d, e, 1). */
void RInstallCallbacksC(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall8 f,
                        RCall8 h, RCall8 k, RCall8 m);
#endif

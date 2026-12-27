#ifndef RLEAF89_H
#define RLEAF89_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Eighty-ninth batch: window, dialog and audio class helpers. Callees are RCall8, virtual calls RVcall75 (slot = byte
 * offset; the object is the self argument). "vt" is an imported vtable symbol; "scratch", "argaddr" and "name" are
 * guest addresses of locals, incoming stack arguments and strings. vbase = obj + the word at (vptr - 0xc). */

/* FUN_001fdde2: slot 0x78(p); u = f(0, 0x40000000, vbase + 100); h(p, u); k(p). */
void RRunSlot78Then(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 f, RCall8 h, RCall8 k);
/* FUN_001feeac: a(p); a(p + 0x18); word +0x30 = 0; byte +0x34 = 1; c(p + 0x4c, name); d(p). */
void RCtorAutoPool(const RGuest70 *g, uint32_t p, uint32_t name, RCall8 a, RCall8 c, RCall8 d);
/* FUN_001ff0c2: vptr = 0x35d968; u = f(); word +4 = u; h(u, p). */
void RCtorRegisterSelf(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h);
/* FUN_00204034: vptr = vt1 + 8; word +4 = word at the global; vptr = vt2 + 8; word +8 = b; a(p + 0xc); c(p + 0xc, word
 * +8 + 0x6c, word +4). */
void RCtorWithGlobalWord(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t global, uint32_t vt1, uint32_t vt2,
                         RCall8 a, RCall8 c);
/* FUN_0020c0a8: unless byte +0x24: f(p, b, 0); word +0x58 = c; word +0x5c = word at g1; word +0x60 = word at g2. */
void RInitUnlessLocked(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t g1, uint32_t g2, RCall8 f);
/* FUN_0020e890 (slot 0xc) / FUN_0020f79c (slot 8): slot(word at p) when it is set and byte +4 is non-zero. */
void RSlotOfHeldIfEnabled(const RGuest70 *g, uint32_t p, uint32_t slot, RVcall75 vc);
/* FUN_00211ae6: vptrs 0x35cfac (+0), 0x35d008 (+0x24), 0x35cfd0 (+0x20); a(p + 0x20, 0x35cf7c); b(p, 0x35cf74); c(). */
void RDtorWindowB(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b, RCall8 c);
/* FUN_002164aa: when f(p, b) is 0: slot 0x10(p + 100, 0, 0x3fd00000). */
void RSlot10IfNotHandled(uint32_t p, uint32_t b, RCall8 f, RVcall75 vc);
/* FUN_0021e300, FUN_00245384: slot 0x1c(p, scratch, p); u = f(scratch); h(scratch); returns the short. */
int16_t RSlot1cThenShort(uint32_t p, uint32_t scratch, RVcall75 vc, RCall8 f, RCall8 h);
/* FUN_002216e8: base(p, s); short +0x58 = short +0x54 != 0; short +0x56 = 0; slot 0x140(p). */
void RSetThenResetFlags(const RGuest70 *g, uint32_t p, int16_t s, RCall8 base, RVcall75 vc);
/* FUN_0023b93a: u = slot 0x1c(p); u = f(vbase, u); h(u); k(). */
void RSlot1cThenChain(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 f, RCall8 h, RCall8 k);
/* FUN_0023d1e8: a(p); b(word +100); word +100 = 0; when word +0x90 is set: cb(p + 0x90, 0x3bf, word +0x94, 0, 0). */
void RDtorWithCallback(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b, RCall8 cb);
/* FUN_0023e0e1: p != 0 ? f() : 0. */
uint32_t RCallIfNonZero(uint32_t p, RCall8 f);
/* FUN_0023e1dc: 0 when short (get() + 0x16) is set and short (get() + 0x12) is 0, else 10000. */
uint32_t RDefaultTenThousand(const RGuest70 *g, RCall8 get);
/* FUN_002471ae: word +8, or def when it is 0. */
uint32_t RWordOrDefault(const RGuest70 *g, uint32_t p, uint32_t def);
/* FUN_002477b8: *f() = a; slot 8 of the object in *f(); returns 0. */
uint32_t RStoreThenRelease(const RGuest70 *g, uint32_t a, RCall8 f, RVcall75 vc);
/* FUN_00248046: for i in 0 .. n: lset(1, short arr[i] - 1, word p + 0x24). */
void RSelectEach(const RGuest70 *g, uint32_t p, int16_t n, uint32_t arr, RCall8 lset);
/* FUN_00250872: i = f(p, b, q); when i == 0 and bit b - 1 of *q is set: *q |= -1 << b; returns word p + 4. */
uint32_t RSignExtendField(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t q, RCall8 f);
/* FUN_00255f86: f(each node following word +8 from word +0x7c); h(). */
void RForEachNode89(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h);
/* FUN_00259c92: i = f(p, b, c); when i == 0: word at (word +8) + 0x48 = p; returns i. */
int RInitLinkOwner(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f);
/* FUN_0026980c: vptrs 0x3644cc (+0), 0x364684 (+0x11c), 0x364578 (+0x10c); a(p + 0x10c); b(p, 0x36449c); c(). */
void RDtorWindowC(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b, RCall8 c);
/* FUN_0026a862: vptrs 0x364d0c (+0), 0x364ec4 (+0x150), 0x364db8 (+0x10c); a(p + 0x12c); b(p, 0x364ce4); c(). */
void RDtorWindowD(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b, RCall8 c);
/* FUN_0026ef3a: vptrs 0x360a4c (+0), 0x360c8c (+0x150), 0x360b20 (+0x108), 0x360b84 (+0x120); a(p, 0x360da4); b().
 * FUN_0026efd8: a(p + 0x150, 0); b(p, 0x360da4, d); the same vptrs. */
void RCtorWindowE(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b);
void RDtorWindowE(const RGuest70 *g, uint32_t p, uint32_t d, RCall8 a, RCall8 b);
/* FUN_0026bdca (0x365988, 0x3659ac, 0x3659d4), FUN_0026c0f0 (0x365c08, 0x365c2c, 0x365c54): vptr = vt + 8; a(p + 4);
 * b(p + 0xc); then the three vptrs at +0, +4, +0xc. */
void RDtorTripleVptr(const RGuest70 *g, uint32_t p, uint32_t vt, uint32_t k0, uint32_t k1, uint32_t k2, RCall8 a,
                     RCall8 b);
/* FUN_0026f292: i = f(a, 1, 0); unless i == -0x10: word i + 0x10 = word q; returns i. */
int RNewNodeWord(const RGuest70 *g, uint32_t a, uint32_t q, RCall8 f);
/* FUN_0019ba98: i = f(a, 1, 0); unless i == -0x10: short i + 0x10 = short q; h(i + 0x14, q + 4); returns i. */
int RNewNodeShortPair(const RGuest70 *g, uint32_t a, uint32_t q, RCall8 f, RCall8 h);
/* FUN_0001832e: base(p, b, s); vptr = 0x346388; word +0xf0 = 0x346468; bytes +0x1f4, +0x1f5, +0x1f6 = 0; word +0x1f8 =
 * 0. */
void RCtorFlagsBlock(const RGuest70 *g, uint32_t p, uint32_t b, int16_t s, RCall8 base);
/* FUN_0002bbaa: when the word at (word +0x22c) + s * 4 is set: f(0, 0, 0, 8). */
void RCallIfSlotSet(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f);
/* FUN_0002bce8 / FUN_0002bf02: short +0x238 = 1; a(p + 0x22c); f(p + 0x22c or p, q); short +0x68 = (word +0x230 - word
 * +0x22c) >> 2; slot 0x78(p); slot 0x6c(p, 7); short +0x238 = 0. */
void RRefillList(const RGuest70 *g, uint32_t p, uint32_t q, int onList, RCall8 a, RCall8 f, RVcall75 vc);
/* FUN_0003269a: r = word +0x1f8; f(r + 0xb8, 0, short +0x226); f(r, 0, short +0x224); h(r + 0xb8, 0); h(r, 0); k(r +
 * 0xb8); k(r); short +0x22e = 0. */
void RResetPair89(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RCall8 k);
/* FUN_0003282a: f(p + 0x34, b); when word +0x98 = w is set: slot 0x20(w + 0x100). */
void RForwardThenSlot20(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RVcall75 vc);
/* FUN_000451be: f(app); slot 0x10(s, 0xca0001, b1, 0), slot 0x10(s, 0xcb0001, b2, 0), slot 0x10(s, 0xcc0001, b3, 0),
 * slot 0x10(s); s = word +0x230. */
void RSendThreeValues(const RGuest70 *g, uint32_t p, uint8_t b1, uint8_t b2, uint8_t b3, uint32_t app, RCall8 f,
                      RVcall75 vc);
/* FUN_0004c836: when word q + 8 is 1: *scratch = word +0x224; slot 8(p + 0x14, word +0x21c, scratch, p, 0). */
void RNotifyOnOne(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t scratch, RVcall75 vc);
/* FUN_0005773a: with w = word +0x88: slot 0xc(w + 0x34) when w is set, else f(). */
void RSlotOfInnerOrCall(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 f);
/* FUN_00078544: i = get(global); when i != 0: a(b); c(b, i, 1, s). */
void RForwardIfApp(uint32_t b, int16_t s, uint32_t global, RCall8 get, RCall8 a, RCall8 c);
/* FUN_000d036c: slot 8(p) when p is set. */
void RReleaseThird(uint32_t p, RVcall75 vc);
/* FUN_000d2f70: f(0x467a, 0, 1, 0, 0, 0); h(w, 2, 0, 1), h(w, 1, 0, 0), h(w, 3, 0, 1); shorts (word (word +0x94) +
 * 0x98) + 0xca and + 0xdc = 0x29; short +0x3dc = 0x58; w = word +0x58. */
void RSetupPageA(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h);
/* FUN_000d3692: f(0x47b4, ...); h(w, 2, 0, 1), h(w, 1, 0, 1), h(w, 3, 0, 0); k(word +0x54 + 0x7e8, 0); the two shorts =
 * 0xd8. */
void RSetupPageB(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RCall8 k);
/* FUN_000de48c: u = get(global); f(scratch, u, 2, 1, 1, 1); h(scratch, p + 0x97e, 0); k(scratch). */
void RFillFromApp(uint32_t p, uint32_t global, uint32_t scratch, RCall8 get, RCall8 f, RCall8 h, RCall8 k);
/* FUN_000f460e: short +0xc8 = s; slot 0x88(p); v = short at p + short +0xc0 * 2 + 0xc4; slot 0x10(w, v); slot 0x3c(w,
 * v, 1); w = word +0xac. */
void RSelectIndexedItem(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc);
/* FUN_0011b25a (low at +0xee, high at +0xf0), FUN_0012dbb8 (low at +0xf4, high at +0xf6): when the packed short pair a
 * matches: slot 0x4c(p, 0, 0, c); returns f(p, a, c). */
int16_t RMatchPairThenForward(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t c, uint32_t lowOff, uint32_t highOff,
                              RVcall75 vc, RCall8 f);
/* FUN_0011f496: *s1 = f(0xe10); h(p + 0x118, s1); *s2 = f(0xe11); h(p + 0x118, s2). */
void RPushTwoLookups(const RGuest70 *g, uint32_t p, uint32_t s1, uint32_t s2, RCall8 f, RCall8 h);
/* FUN_0012050e: when word +4: a(p); i = f(argaddr, 0x20, 0, 0); word +4 = i; returns 0x378 + (i == 0 ? 2 : 0). */
int RReallocBuffer(const RGuest70 *g, uint32_t p, uint32_t argaddr, RCall8 a, RCall8 f);
/* FUN_0012ea10: slot 0xcc(p); q = f(p); h(word q, word q + 4); returns the short of k(p, a, c). */
int16_t RSlotCcThenForward(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t c, RVcall75 vc, RCall8 f, RCall8 h,
                           RCall8 k);
/* FUN_0014d280: vptr = 0x355b28; f(word +4) when set; word +4 = 0; vptr = 0x355b68; h(). */
void RDtorFreeMemberThen(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h);
/* FUN_00164233: f(scratch); h(name); u = k(a, b); m(scratch); returns u. */
uint32_t RGuardedForward(uint32_t a, uint32_t b, uint32_t scratch, uint32_t name, RCall8 f, RCall8 h, RCall8 k,
                         RCall8 m);
/* FUN_0016a2c8: when word +4: f(scratch, word +4, short +8); h(word p, scratch); k(scratch). */
void RBuildAndApply(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 f, RCall8 h, RCall8 k);
/* FUN_0016fa45: when the global holds an object: slot 0x14, then slot 4 of what it holds, and the global is cleared. */
void RShutdownGlobalObject(const RGuest70 *g, uint32_t global, RVcall75 vc);
/* FUN_001716a8: slot 0x30(p + 0x14, 0x37); i = get(global); f(i + 0x7c, p); short +0x20 = 0; slot 0x18(p, 1, 0, 0);
 * returns 1. */
uint32_t RRegisterAndShow(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RCall8 f, RVcall75 vc);
/* FUN_001754da: f(p, e, v, s); short +0x3d4 = *e; short at p + 0x3d6 + *e * 2 = *v; slot 0x30(word +0x168, *v). */
void RRecordSelection(const RGuest70 *g, uint32_t p, int16_t s, uint32_t e, uint32_t v, RCall8 f, RVcall75 vc);
/* FUN_001771bc: f(scratch, a, b, c); slot 0x10(p, scratch); h(scratch). */
void RBuildThenSlot10(uint32_t p, uint32_t a, uint32_t b, uint32_t c, uint32_t scratch, RCall8 f, RVcall75 vc,
                      RCall8 h);
/* FUN_0017c70c: q = f(p, b); when q: word +0x10 = q, slot 0x24(q); returns q != 0. */
int RAdoptAndStart(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RVcall75 vc);
/* FUN_0017e8fc: word 0x3710bc = 0; a(b); when word 0x3710b8: f(0x3710b8), clear it, h(0, 0, 0, 0x21). */
void RShutdownSharedBuffer(const RGuest70 *g, uint32_t b, RCall8 a, RCall8 f, RCall8 h);
/* FUN_00186176, FUN_001861a2: short app + 0x124 = 0; u = f(app); h(u); returns 1. */
uint32_t RClearAppFlagThen(const RGuest70 *g, uint32_t app, RCall8 f, RCall8 h);
/* FUN_00189022: u = f(); when word +0xf4 < u: h(p, b); then k(). */
void RRefreshIfStale(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 h, RCall8 k);
/* FUN_0018e54a: i = f(p, b); when i == 0: slot 0x28(p), slot 0x48(p, 0x49d6); returns i. */
int RInitThenSlots(uint32_t p, uint32_t b, RCall8 f, RVcall75 vc);
/* FUN_0019b56e: when (char)f(q + 4) is non-zero: h(). */
void RCallIfTrue(uint32_t q, RCall8 f, RCall8 h);
/* FUN_001b4416: f(p, 0x73); words +0x114 = 0, +0x118 = b, +0x11c = 2; vptr = 0x357f88; word +0xf0 = 0x358058; word
 * +0x120 = word (word c) + s * 4. */
void RCtorSelectedItem(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, int16_t s, RCall8 f);
#endif

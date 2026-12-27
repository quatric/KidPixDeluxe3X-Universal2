#ifndef RLEAF94_H
#define RLEAF94_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf92.h"

/* Ninety-fourth batch: window and dialog refreshers, pool lookups, tree walkers and guarded dispatch helpers. Callees
 * are RCall8, virtual calls RVcall75; indirect calls through a code pointer stored in guest memory are RCall8 ic(code
 * address, argument). */

/* FUN_00077476: f(a); short at flag = 0. */
void RCallThenClear16(const RGuest70 *g, uint32_t a, uint32_t flag, RCall8 f);
/* FUN_0008bb88: s = f(p); when (short)s: slot 0x84(word +0xcc); gg(p); then h(b, p + 0xa0); byte +0x70 = 1. */
void RRefreshAndMark(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc);
/* FUN_0016a506: f(p, (short)b, c); slot 0x58(p, gg()); i = k(h(), 1); word +0x1c8 = i. */
void RInitThenSetSlot58(const RGuest70 *g, uint32_t p, int16_t b, uint32_t c, RCall8 f, RCall8 gg, RCall8 h, RCall8 k,
                        RVcall75 vc);
/* FUN_00241dd7: i = get(); when p: word i + 0x1c = 0, returns slot 0x14(p); else word i + 0x1c = 0x27a7, returns 0. */
uint32_t RSlot14OrError(const RGuest70 *g, uint32_t p, RCall8 get, RVcall75 vc);
/* FUN_0024abb2: u = f(); when byte q + 0x10 & 2: h(u, q); word global = 0; returns 0; else word global = 0x22; returns
 * 0x22. */
uint32_t RCheckAndRegister(const RGuest70 *g, uint32_t q, uint32_t global, RCall8 f, RCall8 h);
/* FUN_0024e5c0: for each node of the ring at word (word g1): slot 0x118(word node + 8); then o = word (word g2): slot
 * 0xc(o) when non-zero. */
void RRingNotifyThenUnlock(const RGuest70 *g, uint32_t g1, uint32_t g2, RVcall75 vc);
/* FUN_00258c06: when short +4 is 5 and f(b, p + 0x14) is non-zero, or f(b, p + 0x16) is non-zero: h(). */
void RMatchEitherThen(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 h);
/* FUN_00271240, FUN_002714b8: q = f(p, b); when 0: q = slot 8(p); else k1(q, 1); k2(vbase q); slot 0x14(p, q + 0x108);
 * short q + 0x126 = b; returns q. */
uint32_t RFindOrMakeKeyed(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 k1, RCall8 k2, RVcall75 vc);
/* FUN_002712bd, FUN_00271535: when s is 0: slot 8(f()); else h(f(), s). */
void RMakeByKeyOrDefault(int16_t s, RCall8 f, RCall8 h, RVcall75 vc);
/* FUN_002713a2, FUN_0027161a: q = f(p); when 0: q = h(p), word +0xe8 += 1; else k1(q, 0); k2(vbase q); slot 0x14(p, q +
 * 0x108); short q + 0x126 = 0; returns q. */
uint32_t RFindOrMakeCounted(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RCall8 k1, RCall8 k2, RVcall75 vc);
/* FUN_00036582: slot 0x3c(p); i = get(global); when i and j = word (word (i + 8) + 0x80): f(word (i + 8), word j + 8,
 * (short)(j + 0xc), j, 0); h(p, j). */
void RRefreshFromOwner(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RCall8 f, RCall8 h, RVcall75 vc);
/* FUN_0004722c: for u over the vector at global: stop at the first q whose byte +4 & 2 is set and (short)slot 0x28(q,
 * b, c) is non-zero. */
void RFirstHandler(const RGuest70 *g, uint32_t global, uint32_t b, uint32_t c, RVcall75 vc);
/* FUN_0006233e: slots 0x94, 0x90, 0x8c of p; when q = word +0x7c: byte q + 0xc0 = 1; words q + 0xb8, +0xbc = the two
 * words at global. */
void RResetSlotsThenCopy(const RGuest70 *g, uint32_t p, uint32_t global, RVcall75 vc);
/* FUN_0007756a: three times: o = slot 0x30(get(global)); slot 0x10(o, id, (byte)b, 1) with ids 0xca0001, 0xcb0001,
 * 0xcc0001. */
void RBroadcastThree(uint32_t global, uint32_t b, RCall8 get, RVcall75 vc);
/* FUN_000824fc: t = f(word +500, word +0x200); for k below short +0x6a: i = gg(word +500, t + k); when i: h(i, b, c).
 */
void RForEachInRange(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_0008bcd6: when word +0x7c: f(it); g1(b); g2(p + 0x80); u = h(p + 0x96, 0xc, 0); word +0x7c = u; g1(u); g2(p +
 * 0x80); short +0x196 = short +0x86 + 3; g1(0). */
void RRebuildPort(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 g1, RCall8 g2, RCall8 h);
/* FUN_000a634a: when q: f(a, q); n = word q + 0x60 - 1, stored; when 0: slot 4(q). */
void RDropRef94(const RGuest70 *g, uint32_t a, uint32_t q, RCall8 f, RVcall75 vc);
/* FUN_000b7300: slot 8(word it, b) for the pointers in [word +8, word +0xc); then slot 8(word +4, 0) when non-zero. */
void RBroadcastToVector(const RGuest70 *g, uint32_t p, uint32_t b, RVcall75 vc);
/* FUN_000b780a: n = word +0xc - 1, stored; when n < 1: slot 0xc(word +8) and clear it when non-zero; f(global, p). */
void RReleaseWhenZero(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RVcall75 vc);
/* FUN_000cdf0c: when q: slot 4 of word q + 0xff88 and clear it when non-zero; slot 4(q). */
void RDeleteWithMember(const RGuest70 *g, uint32_t q, RVcall75 vc);
/* FUN_000d2ae0: i = f(p + 0x34, word +0x58, b, 0x49d5, 0xc08000); word +0x94 = i; shorts at word (i + 0x98) + 0xca and
 * + 0xdc = 0x29; shorts +0x3b8, +0x3ba = gg(i + 0xb8 and i + 0x170, 3); h(..., 3, 0) for both. */
void RBuildDialogWidgets(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_000d77b6: i = word +0xb4; when i and short (word global + 0x84): c outside the rect at i + 0x7e: slot 0x6c(p, b,
 * c), returns 1; else 0. */
uint32_t RPointOutsideRect(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t global, RVcall75 vc);
/* FUN_000ef3ee: f(word +0x58, 0x98, 0, s ? 2 : 3); short +0xd2 = s; h(get(global)); k(). */
void RSetStateAndNotify(const RGuest70 *g, uint32_t p, int16_t s, uint32_t global, RCall8 f, RCall8 get, RCall8 h,
                        RCall8 k);
/* FUN_000f9ce8: a = slot 0x6c(p), b = slot 0x70(p); when a != -1: for a..b: f(word (word +0x54 + 0x78 + a * 0xb8), 0,
 * 0, 0). */
void RForEachRowHandle(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc);
/* FUN_000fb7d8: when word q + 8 is neither 0x73636874 nor 0xf3636874: f(); else when short +0xb4 is 0x4655:
 * h(get(global), p + 0x88, 0); slot 8(word +0x74). */
void RHandleSchtEvent(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t global, RCall8 f, RCall8 get, RCall8 h,
                      RVcall75 vc);
/* FUN_00101584: slot 0x18(p); short +0x10 = 0; words +0x34 and +4 released with (f, gg) and (h, k) when non-zero and
 * cleared; short +0x38 = 0; returns 0. */
uint32_t RCloseAndReleaseTwo(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RVcall75 vc);
/* FUN_00101dbe: t = word +0x40; q == 0: byte t + 0xc = 0; else word t + 4 = word q, byte t + 0xc = 1; slot 0x50(p). */
void RSetOptionalValue(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc);
/* FUN_0013a53e: when s is -2: short word(+200) + 2 -= 1; f(word +0xa0, word +0xa4); u = a(word (word global + 0xc));
 * b(p); a(u); k(p, 1, 0); byte +0xd4 = 1. */
void RTimerDone(const RGuest70 *g, uint32_t p, int16_t s, uint32_t global, RCall8 f, RCall8 a, RCall8 b, RCall8 k);
/* FUN_0014d0dc: q = alloc(8); c1(q, a); when q and slot 8(q) is 0: slot 4(q); q = alloc(8); c2(q, a); returns q. */
uint32_t RTryTwoImpls(uint32_t a, RCall8 alloc, RCall8 c1, RCall8 c2, RVcall75 vc);
/* FUN_001626d4: a == 0: 0; i = f(); while i and short i + 0x38 != a: i = word i + 0x10; when b: gg(a); returns h(). */
uint32_t RFindByIdThen(const RGuest70 *g, int16_t a, int16_t b, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_001ac022: when q and r = word q + 0xfc: words +0xe, +0x12 = r[8], r[9]; short +0x16 = slot 0x30(r); word +8 =
 * r[2]; short +0xc = r[3]. */
void RCopyDescriptor(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc);
/* FUN_00206230: c = slot 8(p + 0xd4); when byte +0xd0 is 0: u = f(p + 0x58); gg(u, b, d); byte +0xd0 = 1; r = h(p +
 * 0x58, 0, d, p + 0x78); slot 0xc(p + 0xd4) when (char)c; returns r. */
uint32_t RLockedLazyInit(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t d, RCall8 f, RCall8 gg, RCall8 h,
                         RVcall75 vc);
/* FUN_0021fcd6: when (char)f(word p + 0x2c, word q + 10) and (short)slot 100(p): slot 4(p). */
void RCloseOnGoAway(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RVcall75 vc);
/* FUN_0022cf5a: slot 0x48(p, word +0x38); pen(short at table + ushort +0x3c * 2); n = short +0x3e ? (short)f(short
 * +0x3e, word +0x5c) : 1; size(n, n). */
void RApplyPen(const RGuest70 *g, uint32_t p, uint32_t table, RCall8 pen, RCall8 f, RCall8 size, RVcall75 vc);
/* FUN_00255fb4: for each node q of the chain at word +0x7c (next at +8): when f(q, ushort word (q + 0x10) + 0x28): slot
 * 4(q); then h(). */
void RPruneChain(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RVcall75 vc);
/* FUN_00256c74: for each i of the chain at word +0x40 (next +0x1c): slot 4 of word i + 0x24 and clear it; recurse over
 * the chain at word +0x14 (next +8). */
void RReleaseTree(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_00257fac: q = word c + 0x10: slot 0x24(q, b, c, word d + 0xc); word c + 0x20 = 2; word c + 0x10 = a; word (word d
 * + 0xc) + 0x1c += 1; slot 0x14(a). */
void RRebindOwner(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t c, uint32_t d, RVcall75 vc);
/* FUN_0026d60e: when word +0xc: slot 0x2c(p); n = word +0xc; s = f(slot 0xc(p), p + 0x10, n); returns word +0x10 when s
 * is 0; else 0. */
uint32_t RDuplicateToHandle(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc);
/* FUN_0002c50c: when short +0x6c <= s < short +0x6a + short +0x6c: t = f(word +500, word +0x200); i = gg(word +500, s -
 * short +0x6c + t); when i: short i + 0x144 = 1; h(). */
void RMarkRowDirty(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_0002d538: when 0 <= s < (word +0x258 - word +0x254) >> 2: i = word (word +0x254 + s * 4); f(i) when non-zero;
 * slot 0x24(p). */
void RRemoveEntryAt(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RVcall75 vc);
/* FUN_0005a14e: r = 1; when q: s = f(p); r = gg(word q + 8, 0) when word q + 8 (else keep) unless it is 0x2777, then r
 * = h(q, c, 1, d) and, when s and word +0x88, slot 0x28(word +0x88); returns r. */
uint32_t RTryAttach(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, uint32_t d, RCall8 f, RCall8 gg, RCall8 h,
                    RVcall75 vc);
/* FUN_000a5a6e: when q, short q + 4 and word q + 0x10 = t: short t + 0x58 = 1; f(q); short q + 0x22 = 1; word q + 0x38
 * = tick(); word t + 0x48 = gg(); short q + 0x20 = 1. */
void RStartTimerState(const RGuest70 *g, uint32_t q, RCall8 f, RCall8 tick, RCall8 gg);
/* FUN_000c4b0e: f(p, b); when get() and short +0x16 and short +100 is 0: word +0x60 = h(get(), word +0x50, word +0x2c,
 * p). */
void RBindWhenReady(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 get, RCall8 h);
/* FUN_000db9b0: q = word +0x168; s = 0; when q: s = slot 0x34(q); f(p); when word +0x168 is still 0: slot 0xb4(p), slot
 * 0xc4(p, s); slot 0x30(word +0x168, short +0xc0). */
void RReselectView(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc);
/* FUN_0010ffee: when short +0x14: f(p) when byte +0xfa70 and short +0xff78; gg(p, 1) when byte (word +0xffa0) + 4 and
 * short +0xff78; shorts +0xffa4, +0xff78, +0x2c = 0; h(). */
void RResetSession(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_001114aa: i = word +0xffa0; byte i + 4 = b; f(i); b == 0: gg(word +0xffa0); else h(p, 1); when c: k(p, 0, 1, 0).
 */
void RSetEnabledState(const RGuest70 *g, uint32_t p, uint8_t b, uint8_t c, RCall8 f, RCall8 gg, RCall8 h, RCall8 k);
/* FUN_00143256: i = word +0x14; word +0x14 = b; when c: returns slot 0(p); when i != b: short +0x12 = 1; returns 0. */
uint32_t RSetValueOrNotify(const RGuest70 *g, uint32_t p, uint32_t b, int16_t c, RVcall75 vc);
/* FUN_001701b2: i = get(global); 0 when i is 0; q = word i + 0x88: when q is 0 or (short)slot 0x24(q) is non-zero: slot
 * 0x44(p, b); else 0. */
uint32_t RForwardUnlessBusy(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t global, RCall8 get, RVcall75 vc);
/* FUN_00170d6e: when s is -2 and q = word +200: f(q + 0x1c); word q + 0x1c = 0; short global += 1; when short global <
 * short q + 0xa0: short q + 0x20 = 0; h(q + 0x24, 3, 0x544f7574, 0, 0); else slot 0x18(q, 0, 0, 10). */
void RRetryOrFinish(const RGuest70 *g, uint32_t p, int16_t s, uint32_t global, RCall8 f, RCall8 h, RVcall75 vc);
/* FUN_0018160a: index of the first 0x10-byte entry in [word +0x20, word +0x24) with (char)f(entry, b) (-1 when none);
 * returns slot 0x24(p, index). */
uint32_t RSelectMatching(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RVcall75 vc);
/* FUN_001e9946: q == 0: 0xffffffce; short p + 2 != 0x1001: f(p, q); word p + 0xc: slot 0xe4(q, word p + 0xc, word p +
 * 8, word p + 4); else 0xffffffce. */
uint32_t RDispatchRecord(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RVcall75 vc);
/* FUN_001f9172: when slot 0x94(p): slot 0x90(p); when slot 0x88(p): slot 0x84(p); f(p, cb, p); slots 0xa8, 0x5c of p;
 * gg(p). */
void RTearDownWidget(uint32_t p, uint32_t cb, RCall8 f, RCall8 gg, RVcall75 vc);
/* FUN_001fea28: byte +0x25 == 0: f(p, word +0x14, byte +0x26); else h(p, words +0x18, +0x1c, +0x20, byte +0x24); u =
 * word +0xc ? ic(word +0xc, word +0x10) : 0; word +4 = 0; returns u. */
uint32_t RRunPendingRequest(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RCall8 ic);
/* FUN_0020b9c6: cb = word +0x11a; q = cb ? ic(cb, word +0x11e, p) : slot 0xe0(p); when q: slot 0x1c(q); slot 0x10(q,
 * word +0x124); slot 0xe4(p, q); returns q. */
uint32_t RCreateItem(const RGuest70 *g, uint32_t p, RCall8 ic, RVcall75 vc);
/* FUN_0021448c: the checks slot 0x10(p, b) when b, slot 0x14(p, c) when c, word +4 and word +0x10; then 1 when byte
 * +0x60 & 1, or when slot 0x4c(p) is true (after slot 0x38(p)); else 0. */
uint32_t RValidateAndArm(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RVcall75 vc);
/* FUN_002160d8: i = -0x2692; when byte +0x78 is 0: i = f(p, b, c); when i is 0 or -0x2692: slot 0x10(p + 100, 0,
 * 0x3fd00000) unless byte +0x60 & 0xc; when i is 0: -0x2692. */
int RResolveWithFallback(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f, RVcall75 vc);
#endif

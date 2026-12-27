#ifndef RLEAF95_H
#define RLEAF95_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf92.h"

/* Ninety-fifth batch: guarded refreshers, table lookups, record copies, key handlers and list cleanups. Callees are
 * RCall8, virtual calls RVcall75 (RVcall8 for six arguments); slot = byte offset. */

/* FUN_0022156c: when word +0x44 and (short)slot 0x44(p): slot 0x138(p, b); b ? f1() : f2(). */
void RGuardedModeSwitch(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f1, RCall8 f2, RVcall75 vc);
/* FUN_0024a6c7: i = get(); byte i + 0xd9 == 0: word q + 0x1c = 0, word q + 0x10 &= ~2, word global = 0, returns 0; else
 * word global = 0x21, returns 0x21. */
uint32_t RClearFlagOrError(const RGuest70 *g, uint32_t q, uint32_t global, RCall8 get);
/* FUN_00271944: words p + 0x44.. = the ten words at q; f1(p + 8, q, 0); f2(p + 8, q, 0); f1(p + 0x24, q, c); f3(). */
void RCopyTenAndNotify(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, RCall8 f1, RCall8 f2, RCall8 f3);
/* FUN_00042ebe: f(p, b); short +0x58 = short +0x54 != 0; short +0x56 = 0; get(global); slot 0x140(p). */
void RSyncFlagsThenSlot(const RGuest70 *g, uint32_t p, uint16_t b, uint32_t global, RCall8 f, RCall8 get, RVcall75 vc);
/* FUN_0007f786: f(p + 0x48, s); when get() > 2 and s and words +0x52c, +0x528: g(short +0x530 == 0x1975 ? word +0x52c :
 * word +0x528); g(). */
void RPickAndApply(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RCall8 get, RCall8 gg);
/* FUN_00087ea0: q = word +0x130: when 0 and word +0x12c with short (+0xc) 0: f(); else when short q + 0xc == 0: slot
 * 4(q), word +0x130 = 0, h(). */
void RCleanupOrInit(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RVcall75 vc);
/* FUN_0008ba02: u = get(global); i = word +0x198; when the point u is outside the rect at i + 0xa0: s = slot 0x7c(p,
 * short +0x50) else slot 0x74(p, u); word +0x54 = (short)s. */
void RHitTestUpdate(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RVcall75 vc);
/* FUN_000e51d0: s == 0: f(); else when get() > 2 and i = gg(a) with word i + 0x48: h(word i + 0x48); k(). */
void RConditionalApply(const RGuest70 *g, uint32_t a, int16_t s, RCall8 f, RCall8 get, RCall8 gg, RCall8 h, RCall8 k);
/* FUN_000efa2c, FUN_000efdfc: when (key == 8 or key == 0x7f [or '.']) and short +200 == 0x571c and short +0xd2 and i =
 * word +0xcc with short i + 0x6c or +0x6e zero: f(get(global), p + 0x88, p + 0x34); gg(p, 1); h(p); returns 1; else 0.
 */
uint32_t RDeleteKeyHandler(const RGuest70 *g, uint32_t p, uint32_t key, int dotToo, uint32_t global, RCall8 get,
                           RCall8 f, RCall8 gg, RCall8 h);
/* FUN_00173808, FUN_00176544: for k below n: f(word +0x54 + k * 0xb8, strBase + (short +0x3d4 == k) * 3, 1); slot
 * 0x40(p). */
void RSelectRadio(const RGuest70 *g, uint32_t p, uint32_t n, uint32_t strBase, RCall8 f, RVcall75 vc);
/* FUN_001aa44c: shorts p + 0xc = f(word (q + 8)); p + 0xe = 1 when short (word (q + 8) + 0x2a4) and f(..) is 0 else 0;
 * p + 0x10, + 0x12 = shorts +0x2a6, +0x2a8 of it. */
void RLoadFromRecord(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f);
/* FUN_001aa3bc: when q: v = f(word q + 8); gg(q, short +0xc); short +0xc = v; the shorts +0x2a4, +0x2a6, +0x2a8 of word
 * q + 8 are swapped with +0xe, +0x10, +0x12. */
void RSwapWithRecord(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 gg);
/* FUN_00224952: when (char)slot 0x18(p): retry closef(word +4) while it fails with errno 4; on another failure f();
 * then h(). */
void RCloseRetry(const RGuest70 *g, uint32_t p, RCall8 closef, RCall8 errnof, RCall8 f, RCall8 h, RVcall75 vc);
/* FUN_0022933e, FUN_00229486: f(0); tbl = word (get() + 0x1c); when 0 < s <= short tbl and q = word (word (tbl + 4) - 4
 * + s * 8): returns slot(q); else f(0x2a73), 0. */
uint32_t RSlotFromTable(const RGuest70 *g, int16_t s, uint32_t slot, RCall8 f, RCall8 get, RVcall75 vc);
/* FUN_0022a8e3: equal-size rects (words r1, r2) and no flags 0x30 in f6: f(); else q = table entry s: h(q, b, r1, r2,
 * e); err(). */
void RCopyBitsOrTable(const RGuest70 *g, int16_t s, uint32_t b, uint32_t r1, uint32_t r2, uint32_t e, uint16_t f6,
                      RCall8 f, RCall8 get, RCall8 h, RCall8 err);
/* FUN_0023a696: n = (b >> 16) + 1; q = f(word global, n), 0 when it is the sentinel word (word global + 8); r = word q;
 * when r: gg(word global, n); returns r. */
uint32_t RMapPop(const RGuest70 *g, uint32_t global, uint32_t b, RCall8 f, RCall8 gg);
/* FUN_0023e5db: i = get(); word i + 0x40 == 0: word i + 0x50 = 0x2711, returns 0; else word i + 0x50 = 0, returns word
 * i + 0x40. */
uint32_t RTakeOrError(const RGuest70 *g, RCall8 get);
/* FUN_0024a879: q = f(); when short g1 is 0 or word g2 != word q + 4: word g3 = 5, returns 5; else slot 0x20(q) when
 * word q + 0x108; word g3 = 0, returns 0. */
uint32_t RCheckAndSlot20(const RGuest70 *g, uint32_t g1, uint32_t g2, uint32_t g3, RCall8 f, RVcall75 vc);
/* FUN_00256b5a: c != -1: i = word b + 0x24 ? it + c * 0x24 : 0; slot 0x20(p, b, word i + 8); when r = word i + 0x18:
 * slot 0x24(p, r[0..5]). */
void RApplyEntry(const RGuest70 *g, uint32_t p, uint32_t b, int32_t c, RVcall75 vc20, RVcall8 vc24);
/* FUN_0001adf6: q = word +0x1d0: when (short)word q + 0xc: slot 0x18(q); i = get(global); when i and short i + 4: slot
 * 0x14(word +0x1d0). */
void RGuardedOwnerCalls(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RVcall75 vc);
/* FUN_0002c598: u = get(global); for each index from s + 1 below count + 1 (count = (word +0x24c - word +0x248) >> 2):
 * i = f(u, k + s + 1); when short i + 0x10 != -1: h(i, s + k, 1). */
void RShiftRows(const RGuest70 *g, uint32_t p, int16_t s, uint32_t global, RCall8 get, RCall8 f, RCall8 h);
/* FUN_00031c18: v = min(s, short +0x68); short +0x6c = 0; while short +0x6a + short +0x6c <= v: short +0x6c += short
 * +0x20c; when short +0x22e: slot 0xa4(p); slot 0x24(p). */
void RScrollToRow(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc);
/* FUN_00032036: f(word +500); t = gg(word +500, word +0x200); for k below short +0x6a: i = h(word +500, t + k); when i:
 * m(i); short +0x230 = 0; short +0x22a = 1. */
void RResetRows(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 m);
/* FUN_00052df4: when word +0x870: s = slot 0x38(p, 0x426a); when 0 < s < short +0x90: t = short (s * 0xb8 + 0x84 + word
 * +0x8c); t == 1 or 3 ? f(word +0x870) : gg(word +0x870); h(). */
void RChoosePanel(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc);
/* FUN_00070b32: i = word +0xcc; s = f(p); when (short)s: when short i + 0x70: byte +0x70 = 1, gg(p); h(b, p + 0xa0);
 * then when byte +0x70 and short i + 0x70 == 0: k(). */
void RUpdateVisibility(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h, RCall8 k);
/* FUN_0009298e: slot 0x28(p); i = slot 0x1c(p, p + 0x10c, 0x5354524c, s); word +0x108 = i; ok = i == 0; else m = f(i),
 * ok = m == 0, short +0x104 = byte m; gg(word +0x108); returns ok. */
uint32_t RLoadStringResource(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RCall8 gg, RVcall75 vc);
/* FUN_000b23ae: the index of q in the vector [word +0x28, word +0x2c) (word entries): f(p + 0x28, entry address); slot
 * 4(q). Nothing when not found. */
void RRemoveFromVector(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RVcall75 vc);
/* FUN_000c379c: copies words +4, +8, shorts +0xc, +0x16, +0x10, +0x12, +0x34, +0x36 from q; short +0x10 += 1; words
 * +0x40, +0x4c; words +0x50, +0x54 = the two words at global. */
void RCopyRecordFields(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t global);
/* FUN_000c59b0: when f(1): g(f(1), word +0x3c); when word +0x40 and short +0x4a: h(word +0x40), short +0x4a = 0; short
 * +0x16 = 0; short +0x48 = 1. */
void RReleaseDocument(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_000d2568: 0 when word +0x400 is 0 or (short)f1(it) is 0; else while (short)f2(it): f3(it); f4(it); word +0x400 =
 * 0; short +0x404 = 0; returns 1. */
uint32_t RDrainHandleAt400(const RGuest70 *g, uint32_t p, RCall8 f1, RCall8 f2, RCall8 f3, RCall8 f4);
/* FUN_000df0dc: short +0x170 < 0: 1; u = gg(word +0xac, short +0x170); i = slot 0x44(word +0x150, u, b) unless word
 * +0x150 is 0 and f(p) is non-zero; i == 0: 0; h(p); returns i. */
int RTryPlay(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc);
/* FUN_000e7bd4: false unless short (word g1 + 0x84) is 0, (short)f(get(g2)) is 0, i = gg(a) with word i + 0x48; returns
 * (short)h(word i + 0x48) != 0. */
uint32_t RTestPanelHandle(const RGuest70 *g, uint32_t a, uint32_t g1, uint32_t g2, RCall8 get, RCall8 f, RCall8 gg,
                          RCall8 h);
/* FUN_000f224c: slot 4 of words +0xc4 and +0xc0 (cleared); f(word +0xb0, -1); gg(word +0xb0, -1); slot 0x4c and 0x50 of
 * word +0xac with (-1, -1). */
void RReleasePair(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc);
/* FUN_00138060: f(p, b, c, d); y = high short of b, x = low; recenters the shorts +100/+0x68 on x and +0x66/+0x6a on y;
 * short +0x20 = x; short +0x22 = y; word +0xf4 = 0. */
void RRecenterRect(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, RCall8 f);
/* FUN_0013ee66: words p + 0x44.. = the five words at q; f(p, b, c, q); o = word +0x114: when o: slot 0x20(o, b, c, q);
 * slot 0x94(p). */
void RCopyFiveAndForward(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t q, RCall8 f, RVcall75 vc);
/* FUN_00151d38: for each word in [word +0x14, word +0x18): f(it, 0, 1); gg(p + 0x20); when word +0x10: short (it +
 * 0x16) -= 1; h(p + 0x20); k(p + 0x14); m(). */
void RDestroyOwned95(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 m);
/* FUN_00152424: node with strcasecmp(get(word node + 8), get(b)) == 0 in the ring at p + 0x18: returns word node + 8;
 * else 0. */
uint32_t RFindNameInRing(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 get, RCall8 cmp);
/* FUN_0015958e: f(k) for k = 0 .. 15. */
void RCallSixteen(RCall8 f);
/* FUN_001d18e3: 1 when p, word q, word q + 8 or word q + 0xc is 0; 6 when the count test against word g1 or word g2 <
 * word q + 0xc + word p + 0xc fails; else f(p, word q, c, word q + 8, word q + 0xc, d, e), 0. */
uint32_t RAddRangeChecked(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, uint32_t d, uint32_t e, uint32_t g1,
                          uint32_t g2, RCall8 f);
/* FUN_001f1550: f(p); for the counts n = gg(p + 0x50) and then gg(p + 0x3c): k(h(p, i) or m(p, i), 0) for each index;
 * byte +0xe4 = 1. */
void RRefreshAllItems(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 m, RCall8 k);
/* FUN_001f6868: f(vbase p); b = vbase p: when slot 0x94(b): slot 0x90(b); when slot 0x88(b) and word +0xc: gg(word
 * +0xc, p); word +0xc = 0. */
void RDetachFromParent(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc);
/* FUN_0020fe16: o = vbase p + 0xb8; c = slot 8(o); byte +0xf9 = 0; f(vbase p); when byte +0xfa: gg(word +0x1c); when c:
 * slot 0xc(o). */
void RResetFlagsThenUnlock(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc);
/* FUN_0021450a: n = word +0x5c - 1, stored; when n == -1: slot (word +0x60 & 3 == 3 ? 0x60 : 0x54)(p). */
void RReleaseRef95(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_002291a8: f(0); i = get(); s = short i + 0x18; tbl from get(): invalid s: f(0x2a73), 0xffff; else gg(entry, a).
 */
uint32_t RCurrentTableCall(const RGuest70 *g, uint32_t a, RCall8 f, RCall8 get, RCall8 gg);
/* FUN_0023e565: when short (get() + 0x54): f(0); while word (get() + 100): gg(it); h(get()). */
void RDrainQueue(const RGuest70 *g, RCall8 f, RCall8 get, RCall8 gg, RCall8 h);
/* FUN_0024a313: when a, i = f(a), b, j = f(b): gg(i + 4, j + 4); words i + 0x10, + 0x14 = words i + 4, + 8; short i +
 * 0xe = 1; word (get()) = 0, returns 0; else word (get()) = 0x2937, returns 0x2937. */
uint32_t RCopyRectOrError(const RGuest70 *g, uint32_t a, uint32_t b, RCall8 f, RCall8 gg, RCall8 get);
/* FUN_0024f076: when short +0x14: word +4 = 0; i = slot 0x10(p, word +0x10, 1, p + 0x16); short +0x14 = 0 when i is 0;
 * returns word +4 when non-zero; then i = slot 0x10(p, word +8, b, c); word +8 += b when i is 0; returns word +4. */
uint32_t RFillBuffer(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RVcall75 vc);
/* FUN_00255f26: i walks the chain from word (word +0x14 + 0x44) (next at +0x14): 7 when none has get(i + 0x1c) equal
 * (cmp) to the string b; else f(). */
uint32_t RFindNamedEntry(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 get, RCall8 cmp, RCall8 f);
/* FUN_002567c8: when word q + 0x20 is 4: u = word (word q + 0x10 + 0x3c); byte p + 8 & 4 ? slot 0x58(p, ushort u[1] +
 * u) : slot 0x5c(p, ...); when 6: slot 0x60(p, word (word q + 0x10 + 0x2c)); returns 0. */
uint32_t RDispatchEntryKind(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc);
/* FUN_00264a5e: m = byte at mask; compares two values whose byte +7 has the mask bits as flags: returns 0xffffffff, 0
 * or 1. */
uint32_t RCompareFlagged(const RGuest70 *g, uint32_t a, uint32_t b, uint32_t mask);
/* FUN_0006b210: q == 0: word +0xfc = 0, u = 0; else 1 when word q + 0x48 is 0, word +0xfc = q, u = word q + 0x48; f(u);
 * short +0x14a = c; slot 0x20(p, q); gg(p + 0x118); returns 0. */
uint32_t RSetCurrentItem(const RGuest70 *g, uint32_t p, uint32_t q, uint16_t c, RCall8 f, RCall8 gg, RVcall75 vc);
/* FUN_000a05ca: r = f(p + 8, word +0xc, 0, 0); when 0: r = f(p + 0xe8, word +0xec, 0, 0); when 0: r = gg(p, 1); h(p +
 * 8, 1); h(p + 8, short +0x1c); h(p + 0xe8, 1); h(p + 0xe8, short +0xfc); returns r. */
uint32_t RSetupBothLists(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_000b3a20: when word +0x70 is 0: i = f(p), word +0x70 = i; when i: word +0x74 = word +8; word +0x78 = b; words +4,
 * +8 = 0; gg(p + 0x7c, c) when c; returns f(p) == 0; else true. */
uint32_t RBeginTransfer(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f, RCall8 gg);
/* FUN_000c78c0: slot 4 of word +0x250 (cleared); f(word +0x254, word +600, cb, 0); gg(it) for the words in [word
 * +0x254, word +600); word +600 = word +0x254. */
void RClearVectorWith(const RGuest70 *g, uint32_t p, uint32_t cb, RCall8 f, RCall8 gg, RVcall75 vc);
#endif

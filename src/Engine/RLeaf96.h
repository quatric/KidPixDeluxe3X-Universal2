#ifndef RLEAF96_H
#define RLEAF96_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf92.h"

/* Ninety-sixth batch: button state setters, table-dispatch wrappers, rectangle helpers, vector cleanups and record
 * copies. Callees are RCall8, virtual calls RVcall75; slot = byte offset; ic(code address, argument) is an indirect
 * call through a code pointer stored in guest memory. Parameters named f/gg/h/k/m are the callees in order of
 * appearance. */

/* FUN_000f2dae: s == 0x4845: f(word +0x58, id, 0, v) for
 * (0x471b,0),(0x4718,0),(0x4719,0),(0x471b,2),(0x4718,2),(0x4719,2), then f1(); else the same ids with 3,3,3,1,1,1,
 * then f2(). */
void RSetSixStates(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RCall8 f1, RCall8 f2);
/* FUN_0017c990: when f(): q = get(); when (short)slot 0xc(q): slot 0x10(get()); then when word global: gg(it), the word
 * = 0. */
void RShutdownHelper(const RGuest70 *g, uint32_t global, RCall8 f, RCall8 get, RCall8 gg, RVcall75 vc);
/* FUN_001d9c38: r = 2; when short global != short +0x18: u = byte +0x10 & 4 ? p + 0x34 : 0; i = byte +0x10 & 2 ? p +
 * 0x1c : 0; f(b, short +0x18, word +0x14, i, u); r = 0; returns r. */
uint32_t RApplyEntryIfChanged(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t global, RCall8 f);
/* FUN_00221958: when word +0x44 and f1() is non-zero: f2(); else when byte +0x6c & 1: slot 0x140(p, 1); f2(p, b); slot
 * 0x140(p). */
void RHandleWithGuard(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f1, RCall8 f2, RVcall75 vc);
/* FUN_00224a9a: when (char)slot 0x18(p): o = lseekf(word +4, 0, 1); when -1: f(h()); f(0); returns o; else f(0x286f),
 * -1. */
int RFileTell(const RGuest70 *g, uint32_t p, RCall8 lseekf, RCall8 f, RCall8 h, RVcall75 vc);
/* FUN_002289c4: table entry from get(): returns f(q, a, b); invalid: word (get()) = 0x2a73, 0x2a73. */
uint32_t RTableCall2(const RGuest70 *g, uint32_t a, uint32_t b, RCall8 get, RCall8 f);
/* FUN_00228d0c: entry q; u = f(q, a, (ushort)b, c, d); word (get()) = u; returns u; invalid: 0x2a73 (nothing stored).
 */
uint32_t RTableCall4(const RGuest70 *g, uint32_t a, uint16_t b, uint32_t c, int16_t d, RCall8 get, RCall8 f);
/* FUN_0022850a: entry q of table row s: u = slot 0x28(q); word (get()) = u; returns u; invalid: word (get()) = 0x2a73.
 */
uint32_t RTableSlot28(const RGuest70 *g, int16_t s, RCall8 get, RVcall75 vc);
/* FUN_0023cb6c: when p: (char)f(vbase p): when word +0x128 and byte +0x124 is 0: h1(); else h2(); else slot 4(p). */
void RDeleteOrRelease(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h1, RCall8 h2, RVcall75 vc);
/* FUN_00244575: b non-zero and i = f(b): a == b: word (get()) = 0, 0; else f2(b); gg(a, short i + 0xe, i + 0x10); h(b);
 * returns word (get()); else word (get()) = 0x2937, 0x2937. */
uint32_t RCopyHandleData(const RGuest70 *g, uint32_t a, uint32_t b, RCall8 f, RCall8 f2, RCall8 gg, RCall8 h,
                         RCall8 get);
/* FUN_0002edba: 0 unless short +0xb4e, short (word global + 0x84) and word +0xb58; else f(word +0xb60, 9) when
 * non-zero; short g2 = 0; gg(p, word +0xb58, c); h(p, short +0xb54, short +0xb56, c); shorts +0xb56, +0xb54 = -1; slot
 * 0xc4(p, 0); returns 1. */
uint32_t RCommitDrag(const RGuest70 *g, uint32_t p, uint32_t c, uint32_t global, uint32_t g2, RCall8 f, RCall8 gg,
                     RCall8 h, RVcall75 vc);
/* FUN_00031b92: when 0 < s: short +0x6c = (short +0x68 - short +0x6a < s) ? short +0x68 - short +0x6a : s; reset to 0
 * unless 0 <= it < short +0x68; when short +0x22e: slot 0xa4(p); slot 0x24(p). */
void RClampScroll(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc);
/* FUN_0007099e: i = word +0x4c ? f(word +0x4c) : 0; u = word i + 4; dx, dy = b - (short i + 4, short i + 6); when
 * either: gg(word +0x4c, dx, dy), h(word +0x50, word +0x4c, 0, 0) when word +0x50; returns u. */
uint32_t RMoveToPoint(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_0008b3ac: slot 0x78(p, word +0x198, p + 0x1ac, s); words +0x1b4, +0x1b8 = words at word +0x198 + 0xa0; short
 * +0x1c4 = 0; while short +0x1b6 < short +0x196: short +0x1c4 += 1, +0x1b6 += short +0x196; while short (word global +
 * 0x54) < short +0x1ba: short +0x1ba -= short +0x196. */
void RComputeGridPosition(const RGuest70 *g, uint32_t p, int16_t s, uint32_t global, RVcall75 vc);
/* FUN_0008b456: r = 0; when short (word +0x198 + 0xa2) < short +0x196 and short +0x1be == short +0x1b6: slot 0x88(p,
 * 0), r = 1; when short (word global + 0x54) < short (word +0x198 + 0xa6) and short +0x1c2 == short +0x1ba: slot
 * 0x88(p, 1), r = 1; returns r. */
uint32_t RScrollIfAtEdge(const RGuest70 *g, uint32_t p, uint32_t global, RVcall75 vc);
/* FUN_000b36ce: f(word +4, word +8); both = 0; short +0x14 = 0; f(word +0x70, word +0x74); words +0x70, +0x74, +0x78 =
 * 0; gg(it) for 8-byte entries in [word +0x7c, word +0x80); word +0x80 = word +0x7c. */
void RResetTransferState(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg);
/* FUN_000c0b1a: short +0x14 == 0: s = short +0x12; short +0x38 = 0 when s and short +0x3a == 0; = 1 when c; short +0x12
 * = b; returns s; else short +0x38 = 1 when c; returns slot 0x30(p). */
int RSetPendingState(const RGuest70 *g, uint32_t p, uint16_t b, int16_t c, RVcall75 vc);
/* FUN_000c212e: i = word +0x58 != b: when i: f(i); when (short)gg(word +0x58) is 0: h(word +0x58); word +0x58 = b; k()
 * when b. */
void RSwapRetained96(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h, RCall8 k);
/* FUN_000c3804: copies words +4, +8, shorts +0xc, +0x16, +0x10, +0x12, +0x34, +0x36 from q; short +0x10 += 1; when word
 * q + 0x40: word +0x2c = f(it); gg(p + 0x40, it); word +0x3c = 0; word +0x44 = word q + 0x44; returns p. */
uint32_t RCopyRecordWithHandle(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 gg);
/* FUN_000c96ea: f(a) for the 18 global objects. */
void RInitGlobalObjects(RCall8 f);
/* FUN_000cb740: slot 0xc(a) for the 19 global objects. */
void RReleaseGlobalObjects(RVcall75 vc);
/* FUN_000f9c30: u = f(p, s); for the rows a..b (slot 0x6c, 0x70): gg(row, 0, 0, cb, 1); h(row, p, 1); word (word row +
 * 0x98) + 0x184 = word row + 0x78; returns u. */
uint32_t RInstallRowHandlers(const RGuest70 *g, uint32_t p, int16_t s, uint32_t cb, RCall8 f, RCall8 gg, RCall8 h,
                             RVcall75 vc);
/* FUN_00123eac: shorts +0x5d2, +0x5d0 = high, low of b; f(p, b, c, d); short +0x58 = 1; words +0x44.. = five words at
 * d; shorts +0x22, +0x20 = high, low; words +0xdc..+0xe8 = 0. */
void RBeginTrack(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, RCall8 f);
/* FUN_0014a0a8: s = f(p + 4, short +0x18); when b or short +0x1a: gg(p); for each node (next +0xc): h(node) when b or
 * short node + 0x18; f(p + 4, 1); when (short)s is 0: f(p + 4, 0); returns 0. */
uint32_t RRefreshTree(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_0015bd01: f(p, 0x74424d50, b, c, 0); (short)gg(word p, word p + 4) == 0: 0; i = h(word p, word p + 4): when i and
 * k(i, 0) is 0: returns h(word p, word p + 4); m(p); returns 0. */
uint32_t RLoadResource(const RGuest70 *g, uint32_t p, uint16_t b, uint16_t c, RCall8 f, RCall8 gg, RCall8 h, RCall8 k,
                       RCall8 m);
/* FUN_0019d78c: when word p and word +0x1c: u = f(word (word p + 8)); for the words in the vector at word +0x1c: when
 * gg(u, it): returns 1000 / word global; returns 10. */
int RFindPlaybackRate(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 gg);
/* FUN_001d790c: i = word +4; when 0: cb = word (word p + 4): 0 -> word +4 = 0; else i = ic(cb, word word p), word +4 =
 * i, slot 0(q, i, word +8, word +0xc) when i; returns word +4. */
uint32_t RLazyFactory(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 ic, RVcall75 vc);
/* FUN_001e896c: for words +0xd4 and +0xd8: q's word +0xc4 = word p + 0xc4 and slot 0x28(q) when they differ. */
void RSyncTwoChildren(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_001f76f2: o = p + 0x7c; c = slot 8(o); word +0x24 += 1; b = vbase p; slot 0x80(b) unless slot 0x88(b); slot
 * 0xc(o) when (char)c. */
void RBumpAndLock(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_00201508: o = p + 0x28; f(p, c); l = slot 8(o); when byte +0x11d == 0 and byte +0x11c: gg(p + 0x84, c); when word
 * +0x80 < word +0xb0: h(o, 1); slot 0xc(o) when l. */
void RRefreshLocked(const RGuest70 *g, uint32_t p, uint32_t c, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc);
/* FUN_002189c6: i = f(); u = i ? gg(i) : 0; q = h(u); word global = q; when q: slot 0xdc(q, a) unless (short)slot
 * 0xd4(q, a). */
void RDispatchToFront(const RGuest70 *g, uint32_t a, uint32_t global, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc);
/* FUN_0021a694 (slot 0x60), FUN_0021a6f5 (0x5c): invalid p (0 or word +4 != 0x414f424a): word (get()) = 0x29ff, 0x29ff;
 * else when slot 0x50(p, -1) is 0: slot(p, b), slot 0x3c(p); returns word (get()). */
uint32_t RCheckedObjectCall(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t slot, RCall8 get, RVcall75 vc);
/* FUN_002218dc: s = f(p, b), 0 when s is 0; y = high short of b; when word +0x44 is 0 or (short)gg() is 0 or short
 * global <= y: returns s when byte +0x6c & 2 is 0 or y != 0; otherwise 0. */
int RFilterHitResult(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t global, RCall8 f, RCall8 gg);
/* FUN_00243f6c: i = f(0x90); 0: word (get()) = gg(); else q = h(i); word q = 0x52474e20; short q + 12 = 0x10; short q +
 * 0xe = 0; word (get()) = 0; returns i. */
uint32_t RNewRgnHandle(const RGuest70 *g, RCall8 f, RCall8 gg, RCall8 h, RCall8 get);
/* FUN_0024a40d: a and i = f(a), b and j = f(b): r = gg(i + 4, j + 4); words i + 0x10, + 0x14 = words r[0], r[1]; short
 * i + 0xe = 1; word (get()) = 0, 0; else word (get()) = 0x2937, 0x2937. */
uint32_t RCombineRects(const RGuest70 *g, uint32_t a, uint32_t b, RCall8 f, RCall8 gg, RCall8 get);
/* FUN_0024a597: when short g1: q = f(); byte q + 0xd9: word g0 = 0x21, 0x21; slot 0xc(q); words q + 0x108.. +0x114 = 0;
 * short g1 = 0; word g2 = -1; word g3 = 0. word g0 = 0; returns 0. */
uint32_t RResetSelection(const RGuest70 *g, uint32_t g0, uint32_t g1, uint32_t g2, uint32_t g3, RCall8 f, RVcall75 vc);
/* FUN_0026c2d6, FUN_0026c346: when b == 0x6f696e6b: c1 = slot 0x18(p); f(p, p + 4); c2 = slot 0x18(p); when they
 * differ: slot 0x24(p) when c2 is 0 else 0x20; gg(). */
void RTrackStateChange(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RVcall75 vc);
/* FUN_002712fc, FUN_00271574: c = slot 8(p + 0x94); when word +0x78 is 0: u = 0, or when word +0x90: u = word (word
 * +0x88 + 0x14), f(p + 0x7c, word +0x88); else u = word (word +0x70 + 0x10), gg(p + 100, word +0x70); slot 0xc(p +
 * 0x94) when c; returns u. */
uint32_t RPopFromEither(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc);
/* FUN_0000b5c0: q == 0: word p + 0x1c = 0x27a7; else (short)slot 0x20(q) == 0: slot 4(q), word p + 0x1c = 0, 0; else
 * word p + 0x1c = 0x27a8. */
uint32_t RDisposeObject(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc);
/* FUN_000471ce: for the vector entries at global with byte +4 & 0x20: stop at the first with (short)slot 0x2c(q, a, b,
 * c) non-zero. */
void RFirstHandler20(const RGuest70 *g, uint32_t global, int16_t a, int16_t b, uint32_t c, RVcall75 vc);
/* FUN_0006cfe8: i = word (word +0x74 + short +0x54 * 4); when it and i = word i + 4: o = get(global); when o: j =
 * f(word o + 8); when j: k = gg(j, i); when k: h(word +0x58, 1); m(word +0x58, (ushort)n(k)). */
void RSyncFromList(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RCall8 f, RCall8 gg, RCall8 h, RCall8 n,
                   RCall8 m);
/* FUN_00075b94: i = f(p, word +0x58, p + 0x60, a, 0xc08000); word +0x5c = i; for the short +0x60 rows of i (0xb8 each):
 * gg(row); when b: h(1); returns 0. */
uint32_t RBuildRows(const RGuest70 *g, uint32_t p, int16_t a, int16_t b, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_000c7234: 1 when q is 0; i = q + 4; when f(i) and gg(i) is 0: j = h(i), returns j when non-zero; k(m(), i); n(q);
 * returns 0; else 1. */
int RCommitDocument(uint32_t q, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 m, RCall8 n);
/* FUN_000f33f6: slot 4 of word +0xd0 (cleared); t = slot 0x18(word +0xac); i = s, or s + 1 unless s == t - 1; q = f(p,
 * i, 1); word +0xd0 = q; slot 0x38(q). */
void RRebuildCurrentPage(const RGuest70 *g, uint32_t p, int16_t s, RCall8 f, RVcall75 vc);
/* FUN_00120cfe: f(p, b, c, d); u = ushort +0x15c: u < 3: short +0x1e2 = 0xc80, short +0x1e4 = 8; else 0xc88 (u < 5) or
 * 0xc98, short +0x1e4 = 0x10; short +0x1e6 = 0; word +0x1e8 = 0; slot 0x98(p). */
void RPickLayoutByDepth(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, RCall8 f, RVcall75 vc);
/* FUN_00137f3e: when (short)slot 0x78(p) is 0: when (short)fp(q): byte q + 0x70 = 1, f(q), gg(c, q + 0xa0); when byte q
 * + 0x70: slot 0xc4(p, short q + 0xa0, short q + 0xa2); words +0x108, +0x10c = words q + 0xa0, + 0xa4. */
void RTrackPointer(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, RCall8 fp, RCall8 f, RCall8 gg, RVcall75 vc);
/* FUN_00146147: b = false; p non-zero, i = f(p) with byte i + 6 & 0x80, u = gg(i) non-zero, n = h(p) with u < n:
 * byte-swapped word at i + u == 0x74424d50. */
int RIsSignatureAt(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_0015f57c: max |short node + 0x38| over the chain (next +0x14) from word (word global + 0x3c), plus 1; 1 when
 * empty. */
int RMaxIdPlusOne(const RGuest70 *g, uint32_t global);
/* FUN_0016274e: i2 = f(); when word p + 0x10 or +0x14: gg(short +0x38, 0, 0); links p into the list after i2; when h()
 * is 0: word (word global + 0x44) = p. */
void RLinkAfterHead(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_0016c702: f(it) for 12-byte entries in [word +0x10, word +0x14), then word +0x14 = word +0x10; the same with gg
 * and words +0x1c, +0x20; slot 0x18(word +4). */
void RResetTwoVectors(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc);
/* FUN_001ab8fe: i = word +8 != b: when i: f(i); gg(word +8); word +8 = 0; when b: i2 = h(p + 0xc, 0x20, 0, 0); word +8
 * = i2; k(i2, b, p + 0xc, p + 0xc, 0) when i2. */
void RReplaceBuffer(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h, RCall8 k);
/* FUN_001ba7dc: when short p: for the words from word g2 down to word g1: q = word (it - 4): when (char)slot 0x14(q):
 * slot 0xc(q), stop. */
void RFindBusyObject(const RGuest70 *g, uint32_t p, uint32_t g1, uint32_t g2, RVcall75 vc);
/* FUN_001eb1c0: b != 0 and b != 0xfa01: returns f(); o = p + 0x128; c = slot 8(o); gg(p); i = h(p, e, f6), or k(p) when
 * 0; slot 0xc(o) when c; returns i. */
int RGuardedLocked(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t e, uint32_t f6, RCall8 f, RCall8 gg, RCall8 h,
                   RCall8 k, RVcall75 vc);
/* FUN_001f53a6: o = p + 0x128; c = slot 8(o); i3 = f(p, 0); i4 = gg(p, 0); r = h(i4, b, d, 0, e); u = m(i4 + 0x5c);
 * n(i3 + 0x5c, u) when r is 0; slot 0xc(o) when c; returns r. */
int RLockedTransfer(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t d, uint32_t e, RCall8 f, RCall8 gg, RCall8 h,
                    RCall8 m, RCall8 n, RVcall75 vc);
#endif

#ifndef RLEAF93_H
#define RLEAF93_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf92.h"

/* Ninety-third batch: notify wrappers, list walkers, resets, lookups and status helpers. Callees are RCall8, virtual
 * calls RVcall75 (RVcall8 for six arguments); slot = byte offset, the object is the self argument. */

/* FUN_0026f15e, FUN_0026f1ba: slot 0x10(p, q); b = q + word (word q - 0xc); when (char)f(b): h(b); slot 0x24(q). */
void RVbaseNotifySlot24(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 h, RVcall75 vc);
/* FUN_0027269c: c = slot 8(p + off); f(p + 0x104, b); when (char)c: slot 0xc(p + off). */
void RLockAroundCall(uint32_t p, uint32_t off, uint32_t b, RCall8 f, RVcall75 vc);
/* FUN_00270bd2, FUN_00270c18: c = slot 8(p + 0x10); r = word +4 != word +8 ? word (word +8 - 4) : 0; when (char)c: slot
 * 0xc(p + 0x10); returns r. */
uint32_t RTopWithLock(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_00273560: when cbAddr: for each node q of the list at word p: cb(4, 0, 0, c); w(p, cbAddr, q, c); cb(5, 0, 0, c).
 */
void RWalkListCallback(const RGuest70 *g, uint32_t p, uint32_t cbAddr, uint32_t c, RCall8 cb, RCall8 w);
/* FUN_0003921a, FUN_000837b8: a = get(global); when a: u = get(global); h(u, b, 0); then k(p, b, 1). */
void RAppCheckThen(uint32_t p, uint32_t b, uint32_t global, RCall8 get, RCall8 h, RCall8 k);
/* FUN_0007859c: when short +0x298 is 0: f(global, 0x7d1); a(word +0x70); the short = 1; else f(global, 0x7d2); b(word
 * +0x70); the short = 0; then h(). */
void RToggleFlag93(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 a, RCall8 b, RCall8 h);
/* FUN_00089008: when (short)f1(b) and i = f2(b): while (short)f3(i): f4(i); then f5(). */
void RDrainHandleA(uint32_t b, RCall8 f1, RCall8 f2, RCall8 f3, RCall8 f4, RCall8 f5);
/* FUN_0014e843: as RDrainHandleA with the first test inverted; otherwise f6(). */
void RDrainHandleB(uint32_t b, RCall8 f1, RCall8 f2, RCall8 f3, RCall8 f4, RCall8 f5, RCall8 f6);
/* FUN_0008cf18: when word +0x370: f(it), the word = 0; g(p + 600); short +0x374 = 0x10; short +0x36e = 0; word +0x370 =
 * h(p + 0x26e, 0x10, 0). */
void RResetBuffer(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_000979b6: when the word at holder is not p: slot 4 of it when non-zero; the word = p. */
void RReplaceGlobalObject(const RGuest70 *g, uint32_t holder, uint32_t p, RVcall75 vc);
/* FUN_00100384: r = 1; when word +4: when word +0x30 is 6 and short +0x28 is 1 or 4: f(p); r = h(word +4, word +0x58, p
 * + 0x5c, p + 0x14, 0); returns r. */
uint32_t RSubmitWhenSet(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h);
/* FUN_00106936: node with word +0x10 equal to b in the list whose sentinel is p + 8: f(p + 8, node); returns 0. */
uint32_t RRemoveByKey(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f);
/* FUN_0014a242: for each node q of the chain at word +0x14 (next at +0xc): f(q, 0, b); slot 4(q); then the word = 0. */
void RFreeChain93(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RVcall75 vc);
/* FUN_0015b894: when (short)f(a, b): r = h(a, b), or k(a, b, 0) when that is 0; else 0. */
uint32_t RFindOrCreate(uint32_t a, uint32_t b, RCall8 f, RCall8 h, RCall8 k);
/* FUN_001851f6, FUN_00185256: i = get(global); when i: i = h(i, (short)(s + 1)); when i and short i + 0x10 > 0: word
 * +0x7c = k(p, id, i). */
void RLookupAndStore(const RGuest70 *g, uint32_t p, int16_t s, uint32_t id, uint32_t global, RCall8 get, RCall8 h,
                     RCall8 k);
/* FUN_0018c8c4: when b and c: word +0x58 = c, word +0x54 = b; f1(p); f2(p); f3(p); slot 0x30(p + 0x48, 0xffffffff). */
void RSetPairAndRefresh(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f1, RCall8 f2, RCall8 f3,
                        RVcall75 vc);
/* FUN_0019e804: ok = (short b + 6 & 0xf) != 0xf; when ok: f1(c); u = f2(c); f3(b, d, 0, 0); f2(u); f4(c); returns ok.
 */
uint32_t RDrawUnlessFull(const RGuest70 *g, uint32_t b, uint32_t c, uint32_t d, RCall8 f1, RCall8 f2, RCall8 f3,
                         RCall8 f4);
/* FUN_001d7984: i = f(p, q); when i: slot 8(q, i, c, d, e, f6); word +0x14 = f6; word +0x10 = e; h(). */
void RInstallTarget(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, uint32_t d, uint32_t e, uint32_t f6,
                    RCall8 f, RVcall8 vc, RCall8 h);
/* FUN_001ed9d0: i = f(p, b, c, d, e); when 0: g(word +0x128); the word = h(e); returns i. */
uint32_t RRebuildOnZero(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall8 f,
                        RCall8 gg, RCall8 h);
/* FUN_001f0624: c == 3: slot 0x48(p); else u = f(p, c, d); gg(u, b, e), 0. */
uint32_t RDispatchOrForward(uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, RCall8 f, RCall8 gg,
                            RVcall75 vc);
/* FUN_00219f02, FUN_002430eb: when the word at holder is 0: m = alloc(0x24), the word = m, nine words of it are zeroed;
 * returns the word. */
uint32_t RLazyZeroBlock(const RGuest70 *g, uint32_t holder, RCall8 alloc);
/* FUN_0021a29a: when short +0x20 and short +0x2a and i = slot 0x18(p, b): returns word (get()); else word +0x18 = b;
 * word (get()) = 0; returns 0. */
uint32_t RSetFieldChecked18(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 get, RVcall75 vc);
/* FUN_0021a2ec: as RSetFieldChecked18 without the +0x20 test, slot 0x14, field +0x14. */
uint32_t RSetFieldChecked14(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 get, RVcall75 vc);
/* FUN_0022cef2: u = slot 0x34(p); r = u & 0xffff; when u is 0: r = ushort +0x3c; the short = b; pen(short at table + b
 * * 2); slot 0x38(p); returns r. */
uint32_t RSetPenMode(const RGuest70 *g, uint32_t p, uint16_t b, uint32_t table, RCall8 pen, RVcall75 vc);
/* FUN_0023b976: byte +0x16a = f(vbase p); byte +0x169 = 1; when byte +0x16a: slot 0xc(p). */
void RCaptureFlag(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc);
/* FUN_0023bfb4: u = slot 0(p + 0x108); q = f(word +0x10c, u); word +0x138 = q; returns vbase(q) or 0. */
uint32_t RFindAndAdjust(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc);
/* FUN_0024450f: when a and i = f(a): h(i, b, c); word (get()) = 0; returns 0; else word (get()) = 0x2937; returns
 * 0x2937. */
uint32_t RSetOrError(const RGuest70 *g, uint32_t a, int16_t b, int16_t c, RCall8 f, RCall8 h, RCall8 get);
/* FUN_0024c52e: node data d (word node + 8) with short d + 0x10 == b in the ring at word +0xc; returns d or 0. */
uint32_t RFindRingByShort(const RGuest70 *g, uint32_t p, int16_t b);
/* FUN_0024d460: slot 0x70(p); for each node of the ring at word +0xc: slot 0x50(word node + 8). */
void RRingSlot50(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_0001e9aa: u = b == 0 ? 1 : (byte +0x18 == 0 and word global: f(word global, cb, 0), 0); h(p, u, 1). */
void RSetModeHandler(const RGuest70 *g, uint32_t p, int16_t b, uint32_t global, uint32_t cb, RCall8 f, RCall8 h);
/* FUN_00030ef4: when 0 <= s < (word +0x24c - word +0x248) >> 2: f(p + 0x248, word +0x248 + s * 4, word q); else h(p +
 * 0x248, word q); short +0x68 += 1; slot 0x24(p). */
void RInsertAtIndex(const RGuest70 *g, uint32_t p, uint32_t q, int16_t s, RCall8 f, RCall8 h, RVcall75 vc);
/* FUN_00063d6c: when word q + 8 is 7000: f(1); slot 0x70(p); when 0x1b59: slot 0x70(p); h(). */
void RHandleCommand(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f, RCall8 h, RVcall75 vc);
/* FUN_00070466: q = word +100; when q: word q + 0x1b0 ? f(it, q) : slot 4(q); word +100 = 0. */
void RReleaseOwned(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc);
/* FUN_00076714: b == 0xfc and word +0x5c and i = word (word +0x5c + 0x58): (ushort f(p + 0x50, word i + 0xfc, 0) & 5)
 * == 5; else 0. */
uint32_t RTestFlags5(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f);
/* FUN_000772fa: short +0x92 == 0x3a9: slot 0xdc(word +0x6c, b, c); == 0x3aa: slot 0xd4(word +0x70, b, c); returns 0. */
uint32_t RForwardBySelector(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RVcall75 vc);
/* FUN_00093244: i = word +200; when i: f(i, 1, 0, 0); when short i + 0x14: h(i + 0xfa4c, 1). */
void RFlushOwner(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h);
/* FUN_000ba60a: when short +0x7a == 0 and i = f(p, 0): returns i; c = a(); s = b(p); when (char)c: k(1); returns
 * (int)s. */
uint32_t RGuardedQuery(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 a, RCall8 b, RCall8 k);
/* FUN_000c1762: i = word +0x48; false when i is 0 or short i + 0x46 is 0; else r = f(p, i); slot 0x2c(p, 1, 0); returns
 * r == 0. */
uint32_t RTryAdvance(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc);
/* FUN_000ee20a: f(p, 0xffffffff); q = word +0xcc: slot 4(q), the word = 0; short +0xd0 = 0; u = get(global); h(u, 1).
 */
void RClearAndRelease(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 get, RCall8 h, RVcall75 vc);
/* FUN_00101d6c: t = word +0x40: word t = 1, bytes t + 0xc and t + 0xd = 0; i = f(p, b, c); when 0: slot 0x50(p). */
void RResetStateThenRun(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 f, RVcall75 vc);
/* FUN_0010847c: u = get(global); f(u, byte +0x40, byte +0x41, byte +0x42, byte +0x43). */
void RSendColourBytes(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RCall8 f);
/* FUN_0011f0ee: q = word +0x4de8; when q and slot 0x1c(q) is 0: f(); else h(). */
void RChooseRefresh(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RVcall75 vc);
/* FUN_00137efc: when (short)slot 0x78(p): slot 0x80(p); else slot 0x98(p). */
void RSelectSlot(uint32_t p, RVcall75 vc);
/* FUN_00152c34: s = node count of the list whose sentinel is p + 0x10; f(p, 1); r = short at global < s; short global =
 * s; returns r. */
uint32_t RCountAndCompare(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f);
/* FUN_0015fd5c: when short r[0] < r[2] and r[1] < r[3]: f(p, 1, r); else when p and i = h(p): short i + 0xe == 0; else
 * 0xffff. */
uint32_t RRectStatus(const RGuest70 *g, uint32_t p, uint32_t r, RCall8 f, RCall8 h);
/* FUN_0016ffd0: q = word +0x40; when q and i = get(global) and short i + 4: slot 0x18(q); slot 0x14(q). */
void RGuardedPair(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 get, RVcall75 vc);
/* FUN_0017f612: slot 4 of the words +0x14 and +0x18 when non-zero, each cleared. */
void RReleaseTwo(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_00185e84, FUN_00185ef8: q = alloc(size); ctor(q, a, b); when q and (short)init(q, c, 0): slot 4(q), q = 0;
 * returns q. */
uint32_t RNewAndInit(uint32_t size, uint32_t a, uint32_t b, int16_t c, RCall8 alloc, RCall8 ctor, RCall8 init,
                     RVcall75 vc);
/* FUN_00187db8: i = word (word (p + 0x10) + 200); when i, i = word i + 0x40, a = f(i), c = g(i): r = h(b, a, c); k(i);
 * returns r; else 0. */
uint32_t RLockedCall93(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h, RCall8 k);
/* FUN_0018cd60: when (char)c is 8 or '.': i = f(word +0x54, word +0x58); when i: g(..); h(..); k(p); returns 1; else 0.
 */
uint32_t RKeyHandler(const RGuest70 *g, uint32_t p, uint32_t c, RCall8 f, RCall8 gg, RCall8 h, RCall8 k);
/* FUN_001d1688: p or q null: 1; else when ((word p + 4 - word p) >> 2) * -0x55555555 - word global != 0: f(p, q); 0;
 * else 6. */
uint32_t RAddWhenRoom(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t global, RCall8 f);
/* FUN_001d7a82: when word +4 is 0 and i = f(p, q): words +0xc, +0x14 = d; +8, +0x10 = c; slot 0(q, i, c, d). */
void RInstallRange(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, uint32_t d, RCall8 f, RVcall75 vc);
/* FUN_001da85e: r = 2; when short global != short +0xe: i = byte +10 ? p + 0xc : 0; f(b, short +0xe, i); r = 0; returns
 * r. */
uint32_t RApplyIfChanged(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t global, RCall8 f);
/* FUN_001e5094: when the byte at flag is 0: s = f(0x73797376, valaddr), the byte = 1 unless s is non-zero (then
 * unchanged); returns word valaddr > 0x1022. */
uint32_t RSystemVersionAtLeast(const RGuest70 *g, uint32_t flag, uint32_t valaddr, RCall8 f);
/* FUN_001e9b88: i = f(p); when 0: j = g(p, 0); when j != word +0xf0: word +0xf0 = j, word +0xf4 = 0, slot 8(p + 0xec);
 * returns i. */
uint32_t RSyncSelection(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc);
/* FUN_001f9724: c = slot 8(p + 0xb8); byte +0x111 = 0; slots 0xc4, 0x6c, 200 of p; when (char)c: slot 0xc(p + 0xb8). */
void RResetThenSlots(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_00218980: q = f(word (p + 2)); when q: slot 0xb8(q); else a(word (p + 2)); b(). */
void RUpdateWindow(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 a, RCall8 b, RVcall75 vc);
/* FUN_0010268f: f(0); when b == 0x3c0 and word g1 is 0 and d: u = 1, or byte g2 when word d + 4 > 0x2000; word g1 = 0;
 * byte g2 = u; f(). */
void RUpdateSizeFlag(const RGuest70 *g, int16_t b, uint32_t d, uint32_t g1, uint32_t g2, RCall8 f);
/* FUN_0014593d: i = f(n); when i and m = gg(i): memset(m, 0, n); h(i); returns i. */
uint32_t RAllocCleared(uint32_t n, RCall8 f, RCall8 gg, RCall8 ms, RCall8 h);
/* FUN_0006b41c: c = f(p); when (char)c: i = word +0x12c; u = a(1); b(u, i, p + 0x108); slot 0x30(p); returns (char)c !=
 * 0. */
uint32_t RRunWhenReady(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 a, RCall8 b, RVcall75 vc);
/* FUN_000714c4: when word +0x40 is 0: u = f(p, 0x20), the word = u, h(u, word (word global + 0xc), p + 0x44, b, 0);
 * when c: k(). */
void RLazyBuildThenRun(const RGuest70 *g, uint32_t p, uint32_t b, int16_t c, uint32_t global, RCall8 f, RCall8 h,
                       RCall8 k);
/* FUN_001b9f86: q = f(word p, word p + 4); when q != word p + 4: r = word q, slot 4(r) when non-zero; h(). */
void RFindAndRelease(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h, RVcall75 vc);
/* FUN_0014e9d5: i = f(r[2] - r[0], r[3] - r[1], b, c, d); when i: h(i); u = k(i); w(r[0], r[1]); x(r); k(u); returns i.
 */
uint32_t RMakeFromRect(const RGuest70 *g, uint32_t r, uint32_t b, uint32_t c, uint32_t d, RCall8 f, RCall8 h, RCall8 k,
                       RCall8 w, RCall8 x);
#endif

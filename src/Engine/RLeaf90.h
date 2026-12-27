#ifndef RLEAF90_H
#define RLEAF90_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Ninetieth batch: guarded slot calls, list walkers, lazy initialisers and setters of the window, dialog and audio
 * classes. Callees are RCall8, virtual calls RVcall75 (slot = byte offset, the object is the self argument). Globals
 * are guest addresses; vbase = obj + the word at (vptr - 0xc). */

/* FUN_0017487a: s == 0x17: back(color1); s == 0x1e: fore(color2); returns 0. */
uint32_t RSetColourForCommand(int16_t s, uint32_t color1, uint32_t color2, RCall8 back, RCall8 fore);
/* FUN_0017c852: slot 0x34(p) when the word q + 8 is 0x544f7574 and the global word is set. */
void RSlot34OnQuit(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t global, RVcall75 vc);
/* FUN_0017f64e: u = f(p, 0); h(u); k(p); m(). */
void RChainWithZero(uint32_t p, RCall8 f, RCall8 h, RCall8 k, RCall8 m);
/* FUN_00195f32: words +0 = b, +4 = c, +8 = get(global). */
void RInitWithAppWord(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t global, RCall8 get);
/* FUN_001b64ea: i = word +0x18; when it equals word +0x1c: i = word (word +0x24 - 4) + 0x200; returns i - 0x10. */
uint32_t RDequeBack(const RGuest70 *g, uint32_t p);
/* FUN_001ba85e (slot 0x10), FUN_001ba888 (slot 8): when the short at p is set and the globals g0 and g4 differ: slot of
 * the object at word (word g4 - 4). */
void RSlotOfTopWhenEnabled(const RGuest70 *g, uint32_t p, uint32_t g0, uint32_t g4, uint32_t slot, RVcall75 vc);
/* FUN_001d4493 (callback +0x38), FUN_001d61db (+0x40): when set: cb(word +cb+4, word +cb-8, word +cb-4); then free(q).
 */
void RRunAndFreeRecord(const RGuest70 *g, uint32_t q, uint32_t cbOff, RCall8 cb, RCall8 release);
/* FUN_001effb4: q = f(a, b, c); slot 0x18(q). */
void RSlot18OfResult(uint32_t a, uint32_t b, uint32_t c, RCall8 f, RVcall75 vc);
/* FUN_001f7280, FUN_001f73d2: when word +0xc is 0: f(vbase) else h(word +0xc, p). */
void RVbaseOrOwner(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h);
/* FUN_001f7b40: vptr = vt + 8; with w = word +8: when word w + 0x164 is set: a(w), clear it; k(). */
void RDtorClearOwnerWord(const RGuest70 *g, uint32_t p, uint32_t vt, RCall8 a, RCall8 k);
/* FUN_001fa2ea: f(p, q + 4, c); i = word q; word p = i; word p + (word i - 0xc) = word q + 0x14. */
void RCopyVbaseCtor(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t c, RCall8 f);
/* FUN_001f93c4: when byte +0x110 != b: byte +0x110 = b; when b is 0: slot 0x9c(p). */
void RSetFlagOrClose(const RGuest70 *g, uint32_t p, uint8_t b, RVcall75 vc);
/* FUN_001fa114: when word +0x11c is 0: it = slot 0x9c(p); then f(). */
void RLazySlot9cThen(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 f);
/* FUN_001fcff2: when c is 8 and p is non-NULL: slot 0x18(p, d). */
void RSlot18OnEight(uint32_t p, uint32_t c, uint32_t d, RVcall75 vc);
/* FUN_001fdada: when (char)f(vbase) is non-zero: h(). */
void RCallIfVbaseTrue(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h);
/* FUN_00208fd2: when f(p + 8) is 0: malloc(0x10). */
void RAllocIfEmpty(uint32_t p, RCall8 f, RCall8 alloc);
/* FUN_0020e622: base(p); word +0x14 = b; vptr = vt + 8; byte +0x18 = b == 0. */
void RCtorFlagIfNull(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t vt, RCall8 base);
/* FUN_00218450: head = word at the global; for each node following word +0: slot 0xc0(word node + 8, s1, s2, s3). */
void RBroadcastToList(const RGuest70 *g, uint32_t global, uint32_t s1, uint32_t s2, uint32_t s3, RVcall75 vc);
/* FUN_0021b8b8: when word (word (word +0x3c) + 0x20) + 0x14 == c, d == 8 and e - 1 < 2: slot 0x78(p). */
void RSlot78OnMatch(const RGuest70 *g, uint32_t p, uint32_t c, uint32_t d, uint32_t e, RVcall75 vc);
/* FUN_00226b3a: when word p and the word at (that + 4) are set: returns f(); else g(0x2843) and returns 0. */
uint32_t RCallOrReportError(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 h);
/* FUN_00238698: ch = slot 0x18(p); when set f(p + 4, b); h(). */
void RSlot18ThenCall(uint32_t p, uint32_t b, RVcall75 vc, RCall8 f, RCall8 h);
/* FUN_0023b84c: byte +0x169 = 0; when byte +0x16a: slot 8(p). */
void RClearFlagSlot8(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_0024a7ac: q = f(); when byte q + 0xd9: slot 0x24(q); word at the global = 0; returns 0. */
uint32_t RStopAndClear(const RGuest70 *g, uint32_t global, RCall8 f, RVcall75 vc);
/* FUN_0024e124: s = slot 0x58(p); when non-zero: f(p, q), q = p; returns q. */
uint32_t RSwapIfActive(uint32_t p, uint32_t q, RCall8 f, RVcall75 vc);
/* FUN_0025512a: when b < word +0x18: words +8, +0x10, +0x18, +0x24 = 0; slot 8(p, 0, b - word +0x18). */
void RSeekFromStart(const RGuest70 *g, uint32_t p, uint32_t b, RVcall75 vc);
/* FUN_00257cfa: i = word +0x28; when word i + 0x1c is 0: slot 0x28(p), i = word +0x28; returns word i + 0x1c. */
uint32_t RLazyHandle(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_0026719b: when f(a, b) is non-zero: h(); then k(). */
void RUnmapOrReport(uint32_t a, uint32_t b, RCall8 f, RCall8 h, RCall8 k);
/* FUN_0026b112: when byte +0x118: clear it, f(p); when word +0x110: cb(2, 0, 0x3ff00000, word +0x114). */
void RFinishWithCallback90(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 cb);
/* FUN_0026e82c: i = word q; word p = i; word p + (word i - 0xc) = word q + 0x20; word +0x108 = word q + 0x24; f(p, q +
 * 4). */
void RCopyVbaseCtor2(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 f);
/* FUN_0000a120: when the word at g1 is 0: gestalt(0x73797331, g1), gestalt(0x73797332, g2), gestalt(0x73797333, g3);
 * copies the three words to p; returns p. */
uint32_t RSystemVersionWords(const RGuest70 *g, uint32_t p, uint32_t g1, uint32_t g2, uint32_t g3, RCall8 gestalt);
/* FUN_0000da85: when the word at global is 0: i = f(global); when i == 0 and the word is set: reg(cb); returns 0. */
uint32_t RLazyRegisterExit(const RGuest70 *g, uint32_t global, uint32_t cb, RCall8 f, RCall8 reg);
/* FUN_00024802: w = word +0x10; when set: show(w); update(w, 0); when word +0x4c: f(p, it); begin(w); returns short
 * +0x38. */
int RShowModal(const RGuest70 *g, uint32_t p, RCall8 show, RCall8 update, RCall8 f, RCall8 begin);
/* FUN_00028aee: when s is -2: q = word +0xcc; slot 0x114(q); slot 0xa4(q); short q + 0x6f0 = 0. */
void RResetOnMinusTwo(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc);
/* FUN_0002be70: s = slot 0xa4(p, x, y, z); f(p, e); short +0x68 = (word +0x230 - word +0x22c) >> 2; slot 0x6c(p, 7);
 * slot 0x7c(p, short +0x6e); slot 0x30(p + 0x48, 0x24); returns s. */
int RSetupListThenSlots(const RGuest70 *g, uint32_t p, int16_t x, int16_t y, int16_t z, uint32_t e, RCall8 f,
                        RVcall75 vc);
/* FUN_0002dcce: unless s1 or s2 is -1: when 0 <= s2 <= count: f(p, s1, s2, 1); slot 0xb8(p); h(). count = (word +0x24c
 * - word +0x248) >> 2. */
void RInsertWhenValid(const RGuest70 *g, uint32_t p, int16_t s1, int16_t s2, RCall8 f, RVcall75 vc, RCall8 h);
/* FUN_0002e300: word +0xa18 = b; short +0xa1c = d; f1(s, p + 0x56c); i = f2(p, 0x47b6, (short)word +0xa1c); word +0x9f8
 * = i; slot 0x48(p, 0xa8, 0xa8, i, 1); returns 0. */
uint32_t RSetupDialogItem(const RGuest70 *g, uint32_t p, uint32_t b, int16_t s, int16_t d, RCall8 f1, RCall8 f2,
                          RVcall75 vc);
/* FUN_00030a26 (list +0x260, init a), FUN_00030b70 (list +0x254, init a2): a(list); f(list, q); when word +0xb50:
 * h(word +0xb50, 0, 0, 0); slot 0x6c(p). */
void RRefillThenNotify(const RGuest70 *g, uint32_t p, uint32_t q, uint32_t listOff, RCall8 a, RCall8 f, RCall8 h,
                       RVcall75 vc);
/* FUN_00030e86: short +0xb96 = 1; a(p + 0x248); f(p + 0x248, q); short +0x68 = count; slot 0x78(p); slot 0x6c(p). */
void RRefillPlain(const RGuest70 *g, uint32_t p, uint32_t q, RCall8 a, RCall8 f, RVcall75 vc);
/* FUN_000623ee: short +0x92 = s; when s and the short +0x90 are set: slot 0xb4(p, 1, 2); slot 0xd0(p). */
void RSetThenBothSlots(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc);
/* FUN_000703da: 0 unless short +0x72 is set and s equals the short at the global; else slot 0x38(p, that, c, d) as a
 * short. */
int16_t RForwardIfCurrent(const RGuest70 *g, uint32_t p, int16_t s, uint32_t c, uint16_t d, uint32_t global,
                          RVcall75 vc);
/* FUN_000765d8: when word +0x20: a(p + 0x20), clear it; when word +0x1c: b(word (word +8) + 0x68, it), clear it. */
void RReleaseTwoMembers(const RGuest70 *g, uint32_t p, RCall8 a, RCall8 b);
/* FUN_000784de: when s is -2 and q = word +200 is set: v = short slot 0x14(q, 0x138d); f(v * 0xb8 + word q + 0x5c, 2);
 * h(p, 1, 0). */
void RMarkItemOnMinusTwo(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc, RCall8 f, RCall8 h);
/* FUN_00082288: f(word +100, 1, 0); when word +0x70: f(it, 1, 0); short +0x214 = short +0x212; slot 0x20(p). */
void RRestoreSelection(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc);
/* FUN_00092870: slot 0x24(p) when q is set, n is non-zero and n <= the byte at q; else 0. */
uint32_t RSlot24IfInRange(const RGuest70 *g, uint32_t p, uint32_t q, uint16_t n, RVcall75 vc);
/* FUN_00097796: u = slot 0x28(p, b); i = word +4; v = f(p); h(v, i, u, c). */
void RSlot28ThenForward(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RVcall75 vc, RCall8 f, RCall8 h);
/* FUN_000a2cf0: q = word +4; when set and short q + 0x10 != -1: slot 0xc(q), word +4 = 0; then f(). */
void RReleaseUnlessSentinel(const RGuest70 *g, uint32_t p, RVcall75 vc, RCall8 f);
/* FUN_000c0aa8: when b is set slot 0x18(p); else word +0x2c = c and word +0x28 = 0. */
void RSlot18OrReset(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RVcall75 vc);
/* FUN_000ed9fe: base(p, b); vptrs 0x34c7c8 (+0), 0x34c864 (+0x34), 0x34c87c (+0x48), 0x34c8bc (+0x50); short +0xb4 = s;
 * short at g1 = -1; short at g2 = 0x88. */
void RCtorToolbarPalette(const RGuest70 *g, uint32_t p, uint32_t b, int16_t s, uint32_t g1, uint32_t g2, RCall8 base);
/* FUN_00101286: when the short at q is 1: short p3 + 0x10 = 1; slot 0x3c(p3). */
void RSlot3cOnOne(const RGuest70 *g, uint32_t q, uint32_t p3, RVcall75 vc);
/* FUN_00120a68: when s is -2: u = f(word (word g) + 0xc); h(p); f(u); byte +0xd4 = 1. */
void RGuardedInitOnMinusTwo(const RGuest70 *g, uint32_t p, int16_t s, uint32_t global, RCall8 f, RCall8 h);
/* FUN_00143068: slot 0(p) when s is non-zero or short +0x12 is set, else 0. */
uint32_t RSlot0IfActive(const RGuest70 *g, uint32_t p, int16_t s, RVcall75 vc);
/* FUN_0014ce62: v = f(n); word +4 = v; vptr = 0x355aa8; when v is set: v[0..n) = 0. */
void RCtorZeroedBuffer(const RGuest70 *g, uint32_t p, uint32_t n, RCall8 f);
/* FUN_00139c66: u = f(p, b, c, d); w = h(argaddr); k(p + 0xf8, w, d); returns u. */
uint32_t RForwardAndRegister(uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t argaddr, RCall8 f, RCall8 h,
                             RCall8 k);
/* FUN_001f5742: f(p, b, c, d); h(p + 0x180, e); vptrs 0x359c9c (+8), 0x359ba8 (+0), 0x359cb0 (+0x180); k(p, 0, 0, 0,
 * word at the global, 0). */
void RCtorTripleBase(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t global,
                     RCall8 f, RCall8 h, RCall8 k);
#endif

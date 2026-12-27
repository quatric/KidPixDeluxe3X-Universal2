#ifndef RLEAF97_H
#define RLEAF97_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf92.h"

/* Ninety-seventh batch: QuickDraw table wrappers, button group refreshers, text scanners and swap helpers. Callees are
 * RCall8, virtual calls RVcall75; slot = byte offset. get() returns the current-port record whose short +0x18 selects a
 * row of the table at word +0x1c. */

/* FUN_002281f1: entry of the current table row: f(q, a, s1, s2), word (get()) = 0, returns 0; invalid: word (get()) =
 * 0x2a73, 0x2a73. */
uint32_t RTableCall3Ok(const RGuest70 *g, uint32_t a, int16_t s1, int16_t s2, RCall8 get, RCall8 f);
/* FUN_002274ef (slot 8), FUN_00228bba (0x18), FUN_0022876b (0x1c), FUN_00228709 (0x20): u = slot(q, a); word (get()) =
 * u; returns u; invalid: word (get()) = 0x2a73, 0x2a73. */
uint32_t RTableSlotStore(const RGuest70 *g, uint32_t slot, uint32_t a, RCall8 get, RVcall75 vc);
/* FUN_0022836a: valid: word (get()) = 0; returns slot 0x44(q, a); invalid: word (get()) = 0x2a73, returns 0. */
uint32_t RTableSlot44(const RGuest70 *g, uint32_t a, RCall8 get, RVcall75 vc);
/* FUN_00227fb6: valid: f(q, a, b); short q + 0x1c = 0; word (get()) = 0, 0; invalid: word (get()) = 0x2a73, 0x2a73. */
uint32_t RTableCallClear(const RGuest70 *g, int16_t a, int16_t b, RCall8 get, RCall8 f);
/* FUN_0023d68c: c = slot 8(p + 0x118); f(p + 0x104); sixteen words from p + 0x24 = 0; word +0x5c = 1; byte +0xd9 = 1;
 * gg(p); slot 0xc(p + 0x118) when (char)c. */
void RResetPortState(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc);
/* FUN_0026c3b6, FUN_0026c43a: i = word +4; n = slot 0x10(p); word +4 = n; (i != 0) == (n != 0): slot 0x14, sel = ga;
 * else n: slot 0x18, sel = gb; else slot 0x1c, sel = gc; f(p, word sel). */
void RToggleAndNotify(const RGuest70 *g, uint32_t p, uint32_t ga, uint32_t gb, uint32_t gc, RCall8 f, RVcall75 vc);
/* FUN_0004e8b0, FUN_0004fece: f(word p + x, id, id, 1); for the short (p + n) rows of word (p + r), 0xb8 apart: row =
 * it; (short)gg(row, 0) == short +0x70e ? (h(row, 1), k(row)) : (h(row, 1), m(row, 2)). */
void RHighlightRows(const RGuest70 *g, uint32_t p, uint32_t x, uint32_t id, uint32_t r, uint32_t n, RCall8 f, RCall8 gg,
                    RCall8 h, RCall8 k, RCall8 m);
/* FUN_00050fa4: s = slot 0x38(p, b); when s < 0: scan the rows (word +0x570, count short +0x574) for gg(row, 0) == b,
 * stopping early when none; h(). */
void RFindRowThenAct(const RGuest70 *g, uint32_t p, int16_t b, RCall8 gg, RCall8 h, RVcall75 vc);
/* FUN_000b274e: b == 0 or (char)f(b) == 0: 9; g(b) non-zero: 0x2847; else 1 or h(word +4, word +8, short +0x12, short
 * +0x10, b, c) when word +4. */
uint32_t RValidateAndSubmit(const RGuest70 *g, uint32_t p, uint32_t b, int16_t c, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_000c474a: i5 = word +0x40 == 0 ? f(p, short +0xc, word +8, p + 0x40, p + 0x2c) : 0; when gg(1) and short +0x16 ==
 * 0 and i5 == 0: u = h(word +0x40); short +0x4a = 1; word +0x2c = k(word +0x40); slot 0x14(p, m(gg(1), u, word +0x2c,
 * p, b), 0). */
void RLoadAndBind(const RGuest70 *g, uint32_t p, uint16_t b, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 m,
                  RVcall75 vc);
/* FUN_000d05ca: i = f(global); when 0: h(gg(), 100); else for each item: word i + 0x18 ? slot 8(it, i, 0) : k(word i +
 * 0x14, i, 0). */
void RDispatchQueue(const RGuest70 *g, uint32_t global, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RVcall75 vc);
/* FUN_000f2156: loads the two pictures at words +0xc4 and +0xc0 (ids 0x46f6, 0x46e5 or 0x46ef when word +200 != 0x377)
 * when they are 0 using f(0x800000, id, 0) then gg; h(word +0xb0, 0x11); k(word +0xb0, 0x11); slots 0x4c, 0x50 of word
 * +0xac. */
void RLoadPictures(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RVcall75 vc);
/* FUN_0017e418: when short +0x1c and short +0x32: f(p + 0x14, 1); i = word +0x10; s = gg(p, get(global)): non-zero:
 * short +0x34 = word +0x10 != i, returns 1; else short +0x34 = 0, slot 0x20 of word +0x10 and clear it. returns 0. */
uint32_t RTrackAndRelease(const RGuest70 *g, uint32_t p, uint32_t global, RCall8 f, RCall8 get, RCall8 gg, RVcall75 vc);
/* FUN_001e9a7a: i = f(p, 1, 0, d, e); then f(p, 0, u, d, e) for u below gg(p + 0x28) and f(p, 2, u, d, e) for u below
 * gg(p + 0x50) while i is 0; j = h(p, 0): when j != word +0xf0: word +0xf0 = j, word +0xf4 = 0, slot 8(p + 0xec);
 * returns i. */
int RSyncAllItems(const RGuest70 *g, uint32_t p, uint32_t d, uint32_t e, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc);
/* FUN_001f9dc0: i = word +0x24; c = slot 0x94(p); slot 0x90 when c; f(p) when (char)i; slot 0xdc(p, p + 0x3c, p + 0x64,
 * p + 0x8c); gg(p) when (char)i; slot 0x8c(p) when c. */
void RRecalcWithGuard(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RVcall75 vc);
/* FUN_0021573c: 0 when word +4 or word +0x10 is 0; i = word +0x7c; r = slot 0x94(p): r == 0: f(i) when i; slot 0x38(p)
 * when byte +0x60 & 1; else word +0x7c = i; returns r. */
uint32_t RReleaseTrackingRegion(const RGuest70 *g, uint32_t p, RCall8 f, RVcall75 vc);
/* FUN_0021ec16: scans the section header starting at word +0x18 of the text b: skips blanks, i = f(p, b); a '[' with a
 * ']' (memchr) before the line end: word +0x18 = offset + 1, returns the length between; else word +0x18 = i, 0 at the
 * end. */
uint32_t RNextSectionName(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 memchrf);
/* FUN_0022ce08: entry u of the row table at word (get() + 0x38) indexed by word +0x40; s1 = short (f(u) + 2); s2 =
 * gg(s1, word +0x60); size(s2) when they differ. */
void RAdjustTextSize(const RGuest70 *g, uint32_t p, RCall8 get, RCall8 f, RCall8 gg, RCall8 size);
/* FUN_00245b4f: i = f(a); s = -1; when i: j = gg(i); s = short j + 0xe; when b != s: short j + 0xe = b; when b and
 * short j + 0x10: h(i); k(j); m(i); when word (n()) is 0: short j + 0x10 = 0; returns s. */
int RSetHandleFlag(const RGuest70 *g, uint32_t a, int16_t b, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RCall8 m,
                   RCall8 n);
/* FUN_0025ba58: n = f(word b + 0xc, word b + 0x10, ushort p + 0x16); i = word (word b + 0xc + 0x24) + n * 0x24 when
 * valid: slot 0x24(q, n, i, owner); gg(owner, n); release q's word +0x24 when ushort q + 0x16 < ushort b + 0x28;
 * returns 0; else h(). */
uint32_t RRemoveEntryFor(const RGuest70 *g, uint32_t p, uint32_t b, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc);
/* FUN_000125fc: when f(): ushort p + 0x84 <= c and ushort p + 0x86 <= d: shorts +0xa8, +0xaa, +0xac = c, d, b; gg(p);
 * short (word global + 0x34) = 0 when word global; h(); else s = k(short +0x90, +0x92, +0x94): k() when non-zero. */
void RSetWindowSize(const RGuest70 *g, uint32_t p, uint16_t b, uint16_t c, uint16_t d, uint32_t global, RCall8 f,
                    RCall8 gg, RCall8 h, RCall8 k);
/* FUN_000642e4: i = word +300: 0: short +0x70 = 0; else f(); when short i + 0x36 or short +0x70: short +0x70 = 0;
 * gg(f(), word +300); h(p); when word +0xf8: words (it + 0x168), (it + 0x16c) = 9, 8. */
void RRefreshCurrentItem(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h);
/* FUN_0007061e: i = word +0x4c ? f(it) : 0; copies shorts i + 6, + 8, + 10 to +0x46, +0x48, +0x4a; offsets by the
 * origin (short i + 4, + 6); gg(p + 0x44, b, 0, 0). */
void RMakeOffsetRect(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f, RCall8 gg);
/* FUN_000b105a: when b: words b + 0xc, +0x10 = q[0], q[1]; when word b + 0x18 = t: shorts t + 0x60, +0x62 = q's shorts;
 * words t + 0xa0, +0xa4 = q[0], q[1]; o = word (t + 200): slot 0x2c(o, 1, 0); words o + 0x20, +0x24 = q[0], q[1]. */
void RMoveItemTo(const RGuest70 *g, uint32_t b, uint32_t q, RVcall75 vc);
/* FUN_000db1cc: when q = word +0x168: slot 4(q), cleared; for each 16-byte entry in the vectors at words +0x98/+0x9c
 * and +0xa4/+0xa8: slot 0(entry); the end words = the begin words. */
void RDestroyViewEntries(const RGuest70 *g, uint32_t p, RVcall75 vc);
/* FUN_000de51c: q = word +0x148: b == 0: slot 0x80(q); else when short +0x170 != -1 and word +0x150 is 0: slot 0xc0(q,
 * f(word +0xac, short +0x170)); slot 0x98(word +0x148). */
void RRefreshPlayer(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f, RVcall75 vc);
/* FUN_000e7c46: when word +0x5c: q = word (word +0x5c + 0x58); i = word (f(p) + 0x48): s = gg(i, b, c, d): 0 when s is
 * 0; slot 0x38(q) when short i + 0xff94 and q; returns s; else 0. */
int RForwardToPanel(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, RCall8 f, RCall8 gg,
                    RVcall75 vc);
/* FUN_000f66f0: i = f(p); gg(0x467d, 0, 1, 0, 0, 0); when i is 0: slot 0x48(p, 0x4650); word +0xb0 = h(p + 0x34, word
 * +0x58, p + 0xb4, 0x4651, 0xc08000); word +0xb8 = h(.., p + 0xbc, 0x4718, 0xc08000); k(row) for the short +0xbc rows;
 * slot 0x50(p); returns i. */
int RBuildTwoRowSets(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RCall8 k, RVcall75 vc);
/* FUN_0011a848: u = f(p, b, c, d); short +0xee = gg(0x92e, -1, 0, 0, -1); a = get(global); short +0xf2 = strlen(word a
 * + 0x10); shorts +0xf0, +0x302 = 0; word +0x300 = 0; strncpy(p + 0xf4, word a + 0x10, 0xff); shorts +0x3c, +0x3e,
 * +0x40 = 0x10, 0x18, 0x20; slot 0x94(p, 0x18); returns u. */
uint32_t RInitNameEditor(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, uint32_t d, uint32_t global, RCall8 f,
                         RCall8 gg, RCall8 get, RCall8 strlenf, RCall8 strncpyf, RVcall75 vc);
/* FUN_0017c15c: slot 0x28 of word +0x10 (cleared); short +0xa4 == 0: f(p + 0x30, 1); else gg(p + 0x30, short +0xaa ?
 * 300 : 3000, 0x544f7574, 0, 0); h(p + 0x14, 1); short +0x2e = 0. */
void RRestartTimer(const RGuest70 *g, uint32_t p, RCall8 f, RCall8 gg, RCall8 h, RVcall75 vc);
/* FUN_001abf0c: i = word +8: swaps word i + 0x28 / +0xc, shorts i + 0x2c / +0x10, i + 0x24 / +0x16, i + 0x32 / +0x12, i
 * + 0x34 / +0x14; short (word (i + 0x4c) + 0x88) = 1; f(word i + 0x3e, word i + 0x42). */
void RSwapRecordFields(const RGuest70 *g, uint32_t p, RCall8 f);
/* FUN_0021ecbe: n = strlen(c); cached offset hit (word +0x1c, word +0x20 == n, g(c, text + word +0x1c, n) == 0): word
 * +0x18 = word +0x1c; returns 1; else rescans with h(p, b) until a section of length n matches (stores word +0x1c,
 * +0x20); 0 when none. */
uint32_t RFindSection(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t c, RCall8 strlenf, RCall8 cmp, RCall8 h);
/* FUN_0022d1d4: i = slot 0x34(p): 0: u = short +0x3e; short +0x3e = b; n = b ? (short)f(b, word +0x5c) : 1; pen(n, n);
 * slot 0x38(p); returns u; else err(i), 0xffff. */
uint32_t RSetPenSizeChecked(const RGuest70 *g, uint32_t p, int16_t b, RCall8 f, RCall8 pen, RCall8 err, RVcall75 vc);
#endif

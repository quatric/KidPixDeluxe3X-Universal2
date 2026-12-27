#ifndef RLEAF187_H
#define RLEAF187_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-eighty-seventh batch: two window record toggles that look their window up through the instance table.
 * Callbacks are op(code, a, b, c, d) dispatchers: 1 getInst, 2 lookup(table, id, short, outAddr), 3 getObj, 4
 * cast(obj), 5 enter(owner), 6 leave(owner), 7 relayout(table, window, short, word) returning a short, 8 refresh(owner
 * words), 9 applyOwner(n), 10 finishWindow(w8, w9), 11 queryState(table), 12 setState(table, 1), 13 hide(table, w), 14
 * show(table, w), 15 touch(table, w), 16 finish(p). */

/* FUN_001b3d6c: window w = lookup(word (getInst() + 8), word p + 8, short p + 0xc); s = slot 0x30 of w, short w + 0x3a
 * = 1, short p + 0xe = relayout(word (inst + 8), w, short p + 0xe, word p + 0x10); with the cast of getObj() having
 * word +0x88 -> word +0x5c -> word +0x58 whose word +0xfc is w, applyOwner(that); word p + 0x10 swaps 3 and 2; slot
 * 0x2c gets (short p + 0x14, 0); short p + 0x14 = s; short w + 0x3a = 0; finishWindow(word w + 0x20, word w + 0x24). */
void RFlipWindowRecord(const RGuest70 *g, uint32_t p, uint32_t scratch, RVcall75 vcall, RCall8 op);
/* FUN_001ad232: owner = cast(getObj()) or 0; w = lookup(word p + 8, word p + 0x48, short p + 0x46); with a window the
 * word w + 0x34 (low short f) is read first and the owner entered: f == 0 and short w + 0x34 == 0 asks queryState
 * (non-zero sets state 1), slot 0x40 and hide(table, w); f != 0 with short w + 0x34 != 0 runs slot 0x44, show(table,
 * w), slot 0x2c (short (word table + 0x2a6) == 0, 0) and touch(table, w); the owner is left; finish(p) always runs. */
void RFlipWindowState(const RGuest70 *g, uint32_t p, uint32_t scratch, RVcall75 vcall, RCall8 op);
#endif

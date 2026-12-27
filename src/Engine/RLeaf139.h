#ifndef RLEAF139_H
#define RLEAF139_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-thirty-ninth batch: two buffered-lookup dispatchers, a numeric-range control check, an object creation
 * with registration and a keyed table search. Stack locals are scratch guest addresses. */

/* FUN_001810f8 / FUN_0018143c: find(scratch, p1, p2) fills the record (word scratch + 4 = length, word scratch + 8 =
 * buffer); a null buffer calls none(p1, p2, p2 & 0xff), else with(p1, p2, buffer, length, p2 & 0xff); the buffer is
 * released with release(buffer). */
void RLookupDispatch(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCall8 find, RCall8 none,
                     RCall8 with, RCall8 release);
/* FUN_001544a4: reads the selection (tag 0x73656c65, short pair at scratch + 4) and text (tag 0x63667374, word at
 * scratch) of control p1 with getData(ctl, 5, tag, 4, addr, scratch + 8); when cbTok is tokA or tokB the text is
 * copied, the selected range deleted (start, end - start) and the remainder's integer value checked against [lo, hi];
 * the text is released; otherwise true. */
int RSelectionInRange(const RGuest70 *g, uint32_t ctl, uint32_t cbTok, uint32_t tokA, uint32_t tokB, int32_t lo,
                      int32_t hi, uint32_t scratch, RCall8 getData, RCall8 copy, RCall8 del, RCall8 getInt,
                      RCall8 release);
/* FUN_000afeb4: the word pair at pairAddr is stored to out; when check(p1) is 0 an object (alloc(12), words +4/+8 = the
 * pair, word +0 = vtbl) is initialised with init(obj, word p1 + 0x28, p3, id, out): 0 registers it with reg(p1 + 0x34,
 * p1 + 0x34, scratch holding obj), failure calls vcall slot 4 on it and restores the pair; returns the status. */
int32_t RCreateRegistered(const RGuest70 *g, uint32_t p1, uint16_t id, uint32_t p3, uint32_t out, uint32_t pairAddr,
                          uint32_t vtbl, uint32_t scratch, RCall8 check, RCall8 alloc, RCall8 init, RCall8 reg,
                          RVcall75 vcall);
/* FUN_00274ede: searches the groups of the table from get(p1) (group count short +2, group offset short +8 + 8 * i; per
 * group a count short and short pairs with the id at +4 * k + 4) for id; when found runs prep(p1) into short scratch,
 * fix(id, table, scratch, group, k, i) and finish(p1, short scratch) and returns its result when the index is still
 * below the count; otherwise 0x28a3. */
uint32_t RFindKeyedEntry(const RGuest70 *g, uint32_t p1, uint16_t id, uint32_t scratch, RCall8 get, RCall8 prep,
                         RCall8 fix, RCall8 finish);
#endif

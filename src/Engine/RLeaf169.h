#ifndef RLEAF169_H
#define RLEAF169_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf151.h"

/* Hundred-and-sixty-ninth batch: a window item refresh that swaps its attached object and a condition-variable timed
 * wait. */

/* FUN_001adbae: inst = getInst(); lookup(word inst + 8, word p + 0xc, short p + 0x10, scratch [= the found record]); on
 * a hit: old = word p + 0x14, word p + 0x14 = wrap(make(word p + 8, rec)), oldPos = word p + 0x18, word p + 0x18 =
 * (high: (rec[+0x20] >> 16) + (rec[+0x24] >> 16)) / 2, (low: (short rec[+0x20] + short rec[+0x24]) / 2) packed,
 * attach(word p + 8, rec, old); a non-null old goes through release(old) and discard(old); finally the pair from
 * layout(rec[+0x20], rec[+0x24], oldPos, scratch + 4 [two zero shorts]) is passed to apply(rec, lo, hi). */
void RRefreshItemAttach(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 getInst, RCall8 lookup, RCall8 make,
                        RCall8 wrap, RCall8 attach, RCall8 release, RCall8 discard, RCallPair151 layout, RCall8 apply);
/* FUN_001fe3d8: waits on the condition at p + 0x38 with the mutex at p + 0xc for ns nanoseconds (64-bit, lo / hi), only
 * from the owning thread (word p + 8, tested with equal(self(), owner)); the owner word is cleared during the wait and
 * restored to self() afterwards; the span is split into seconds / nanoseconds in the timespec at scratch (words, sec
 * then nsec; spans up to 1000000000 with a zero high word go straight into nsec). Returns 1 on a timeout (code 0x3c), 0
 * on a wake; any other code or a foreign thread reports fail(code) (1 for the foreign thread) and returns 0. */
int RCondTimedWait(const RGuest70 *g, uint32_t p, uint32_t lo, uint32_t hi, uint32_t scratch, RCall8 self, RCall8 equal,
                   RCall8 timedWait, RCall8 fail);
#endif

#ifndef RLEAF192_H
#define RLEAF192_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf111.h"

/* Hundred-and-ninety-second batch: configured start sounds, a conditional float setter and a process finder. */

/* FUN_000ee2fa: for i = 0..3 get(cfg, i, outShortAddr) reads the "startSoundID" of the i-th entry (0 = found); a
 * non-zero id builds obj = alloc(0x44), ctor(obj, id, kind) with kind 2 for entries 0, 1 and 3 and 1 for entry 2,
 * stores it at word p + 0x110 + i * 4 and calls its slot 8. open(scratch) opens the configuration (cfg = word at
 * scratch) and close(cfg) ends it. */
void RLoadStartSounds(const RGuest70 *g, uint32_t p, uint32_t scratch, RCall8 open, RCall8 get, RCall8 alloc,
                      RCall8 ctor, RVcall75 vcall, RCall8 close);
/* FUN_001faf5a (a float setter with an optional clamp pass; word p + 0x104 holds the value, p + 0x1c / +0x20 the two
 * sub objects, byte p + 0xfa a range flag): an unchanged value returns; with the flag the doubles (f, (u >> 16) * 65536
 * + (u & 0xffff) + f) at scratch go to inRange(word p + 0x1c, scratch) (non-zero cancels the pre / set step but marks
 * the range hit); slot 0x94 of the virtual base object (p + word (vtable - 12)) decides: false skips setting unless
 * pending and clears it, true with a pending range runs pre(word p + 0x1c); the set(word p + 0x1c, f) follows for a
 * pending range; a non-hit range then calls clearRange(word p + 0x20, 0, 0), a still pending range post(word p + 0x1c);
 * word p + 0x104 = f. */
void RSetFloatWithRange(const RGuest70 *g, uint32_t p, uint32_t fBits, uint32_t u, uint32_t scratch, RVcall75 vcall,
                        RCall8 inRange, RCall8 pre, RCall8 set, RCall8 clearRange, RCall8 post);
/* FUN_00268d7c (process finder; the record p: words +0 / +4 target, +8 name string, +0x18 / +0x1c current serial pair,
 * +0x20 / +0x24 previous): ops 1 getNext(addr), 2 same(a, b, flagAddr), 3 info(addr), 4 dictGet(dict), 5 nameOf(p + 8),
 * 6 compare(a, b), 7 release(dict). Advances the current process until it matches the target (same process or equal
 * name) and copies its serial pair to out; returns 0 on a match, 4 when the comparison itself fails and 0x2712 when the
 * iteration ends or the previous process cannot be taken. */
uint32_t RFindProcess(const RGuest70 *g, uint32_t p, uint32_t out, uint32_t scratch, RCall8 op);
#endif

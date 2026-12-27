#ifndef RLEAF196_H
#define RLEAF196_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-ninety-sixth batch: an event kind dispatcher and a sample stream pump. */

/* FUN_001531ee (ev = event record, out = result short; the object p keeps short +0x24 / +0x26, the list at +0x10
 * (sentinel p + 0x10, nodes: next word +0, item word +8), the fallback callback at word +0x20): short p + 0x26 non-zero
 * forwards to slot 0x28. Otherwise kind word ev + 0: 0 runs slot 0x20 and sets *out = 1 (returns 0); 1, 2, 4 return
 * slot 0x20; 3: a zero short ev + 8 returns 0 (clearing *out unless short p + 0x24 is set); else the list item whose
 * short +0 equals it: a non-zero short item + 0x16 loops asking check(word at gAddr, short item + 0x14) (skipped while
 * the word is 0) and slot 0x18 (short item + 0x14) until the check passes (returns 1) or slot 0x18 returns 0 (returns
 * 0); a missing item or zero flag calls cb(ev) when set, sets *out = 0 and returns its result; any other kind
 * returns 1. */
uint32_t RDispatchEventKind(const RGuest70 *g, uint32_t p, uint32_t ev, uint32_t out, uint32_t gAddr, RVcall75 vcall,
                            RCall8 check, RCall8 cb);
/* FUN_0023d2d2 (p: word +100 sink, +0x108 source record (two words), +0x10c current record, +0x110 / +0x114 position
 * and remaining, +0x170 chunk limit, +0x80 / +0x84 frame size / rate, byte +0xd8 stop, byte +0xd9 running, double +0x24
 * total): after hook(p + 0xa0, b) and clearing the stop flag, each pass (record at scratch: +0 = 1, +4 = word +0x84, +8
 * = size, +0xc = word +0x110, +0x10 = size / word +0x80) calls write(sink, p + 0x24, scratch + 0x10, scratch) (non-zero
 * ends), advance(p + 0x104, word +0x80 * frames, 1) and adds the frame count to the double total; the loop stops when
 * running clears, the stop flag is set or there is no current record. */
void RPumpSamples(const RGuest70 *g, uint32_t p, uint32_t b, uint32_t scratch, RCall8 hook, RCall8 write,
                  RCall8 advance);
#endif

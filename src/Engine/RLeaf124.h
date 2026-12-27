#ifndef RLEAF124_H
#define RLEAF124_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-twenty-fourth batch: a byte-swapped header copy, an enable-state edge and a flagged bit-stream writer. */

/* FUN_00033a82: a 0x1e-byte block is built at scratch from the big-endian shorts at src: short i (0..11) = swapped
 * short src + 2 * i, short 12 = 0, short 13 = swapped short src + 0x18, short 14 = swapped short src + 0x1c; call(p1,
 * scratch, c, d, e) and its short result is returned. */
int16_t RSwapHeaderCall(const RGuest70 *g, uint32_t p1, uint32_t src, uint32_t scratch, uint32_t c, uint32_t d,
                        uint32_t e, RCall8 call);
/* FUN_0023ca98: s = state(); on = word p + 0x128 set and s == 0; want = want ? byte p + 0x124 ^ 1 : 0; when they
 * differ: on runs a(h), b(h), else c(h), d(h), with h = p + 0x108 (0 for a null p); byte p + 0x124 = s != 0. */
void RSyncEnableEdge(const RGuest70 *g, uint32_t p, uint32_t want, RCall8 state, RCall8 a, RCall8 b, RCall8 c,
                     RCall8 d);
/* FUN_0024f32a: flags = byte rec + 10 (put 1 unit); bit 0: put 4 units of the word rec; bit 1: the word rec + 4; bit 2:
 * put 2 units of the short rec + 8; then byte rec + 11 entries of twelve bytes from rec + 12: put 4 units of the word,
 * put 2 of the next word >> 1 and put 2 of the following word >> 1. Any non-zero put result returns word p + 4;
 * completion stores 0 there and returns 0. */
uint32_t RPutFlaggedRecord(const RGuest70 *g, uint32_t p, uint32_t rec, uint32_t scratch, RCall8 put);
#endif

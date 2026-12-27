#ifndef RLEAF121_H
#define RLEAF121_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf118.h"

/* Hundred-and-twenty-first batch: a hit-tested wheel step, listener add and remove over a vector of (target, data)
 * pairs, and a timer restart. */

/* FUN_0002a37c: with owner = get(dat) set and vcall(owner, 0x148) == 0 and busy() clear: last = short p + 0x6a - 1; the
 * point (x = low short of pt, y = high) inside x in [short p + 0x254, short(p + 0x258 + last * 8) + 0x14) and y in
 * [short p + 0x256, short(p + 0x25a + last * 8) + 0x1e): a non-zero short at p + 0x6f0 returns 1; else delta = -delta
 * when wheel == the short at gAddr; vcall(p, 0x68, delta < 1); returns 1. Otherwise 0. */
uint32_t RWheelStep(const RGuest70 *g, uint32_t p, int16_t wheel, int16_t delta, uint32_t pt, uint32_t dat,
                    uint32_t gAddr, RCall8 get, RVcall75 vcall, RCall8 busy);
/* FUN_001fcdb8: a null target is thrown (thrower(0xffffffce)); the pair (a, b) is searched in the vector of eight-byte
 * entries from word p + 4 (end = word p + 8); at the end append(p + 4, scratch) with the pair at scratch, a clear byte
 * p + 0x10 runs vcall(p, 0x10, 0x1fcc0c, p) and sets it; the walk stops at the matching entry (re-read, so the appended
 * one). */
void RListenerAdd(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, uint32_t scratch, RCall8 thrower,
                  RCall8 append, RVcall75 vcall);
/* FUN_001fcc44: the pair (a, b) found in the vector is erased with erase(p + 4, entry); then a set byte p + 0x10 with
 * empty(p + 4) non-zero runs vcall(p, 0x14, 0x1fcc0c, p) and clears the byte. */
void RListenerRemove(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RCall8 erase, RCall8 empty, RVcall75 vcall);
/* FUN_00045052: reset(p); a held timer (word p + 0x238) is invalidated and released; a new one is create(alloc, now +
 * 0.5, 0, 0, 0, 0x44d04, scratch) with five words at scratch (0, word p + 0x2c, 0, 0, 0), stored at p + 0x238 and, when
 * made, added to the current loop with mode. */
void RRestartTimer121(const RGuest70 *g, uint32_t p, uint32_t alloc, uint32_t mode, uint32_t scratch, RCall8 reset,
                      RCall8 invalidate, RCall8 release, double (*now)(void), RTimerCreate118 create,
                      uint32_t (*current)(void), RCall8 add);
#endif

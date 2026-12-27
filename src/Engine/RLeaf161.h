#ifndef RLEAF161_H
#define RLEAF161_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-sixty-first batch: an audio chunk read step and a media sample append step (running double positions kept
 * in guest memory). Stack locals are scratch guest addresses. */

typedef uint32_t (*RCallD161)(uint32_t a, double d);

/* FUN_001ecd86: out = word p1 + 0x20 .. via chunk = open(p1 + 0x20, word (word p1 + 4) + 0x1e8, word p1 + 0x1c); when
 * ready(word p1 + 4): status = read(word p1 + 4, scratch, p1 + 0x3c, word p1 + 8, word p1 + 0x1c, chunk) and the double
 * at p1 + 0x3c grows by (unsigned) word p1 + 0x1c, else -0x27; with byte p1 + 0x14 set or status 0, a failing
 * check(chunk) sets byte (word p1 + 4) + 0x298 and gives -0x72, a passing one clears the byte and a zero status fills
 * the 14-word description at p2 (sound type 'soun') and returns 0; otherwise the description is zeroed and the status
 * returned. */
int32_t RAudioChunkStep(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCall8 open, RCall8 ready,
                        RCall8 read, RCall8 check);
/* FUN_0019c762: the track state s = word p1 + 4: with a player (word word s + 0x24) set(player, double s + 8 * 0.98);
 * reset(s + 0x28, word s + 0x18), word s + 0x18 = 0, seek(s + 0x28, p2); the type flags from the short pair of word p1
 * + 8 (type 1 or 3 and the mode shorts) give kind and flag for load(p1, p2, kind, flag, 0, scratch); on success the
 * player's apply (word player + 0x24) may veto, the position p2, the loaded word, the double s + 0x10 += s + 8 and
 * update(player, new position) are stored/called; returns the status. */
int32_t RTrackAdvance(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCallD161 setPos, RCall8 reset,
                      RCall8 seek, RCall8 load, RCall8 apply, RCallD161 update);
#endif

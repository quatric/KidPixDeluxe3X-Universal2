#ifndef RLEAF118_H
#define RLEAF118_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-eighteenth batch: a playback-state step, a repeating timer setup, a vector reserve and a chunk walk that
 * fills a flag pair. */

typedef double (*RDouble2_118)(uint32_t a, uint32_t b);
typedef uint32_t (*RFixed118)(double d);
typedef uint32_t (*RTimerCreate118)(uint32_t alloc, double fire, double interval, uint32_t flags, uint32_t order,
                                    uint32_t callback, uint32_t info);

/* FUN_00085118: with obj set: when flags (byte obj + 0xc0) bit 1 is clear: n = count(word obj + 0x88); n below the
 * signed word obj + 0xb0: seek(h, fix(scale(obj + 0x90, n))); then clear(h, 0), prepare(h); with bit 0 set also
 * start(h, 0), arm(h, 0, 0) and bit 1 is set; with bit 1 set it is only cleared. h = word obj + 0x88. The first seek's
 * arguments are not shown by the decompiler: h and the fixed-point value are assumed. */
void RPlaybackStep(const RGuest70 *g, uint32_t obj, RCall8 count, RDouble2_118 scale, RFixed118 fix, RCall8 seek,
                   RCall8 clear, RCall8 prepare, RCall8 start, RCall8 arm);
/* FUN_001fedc4: words p + 0x38.. + 0x48 zeroed and word p + 0x3c = p; the timer is create(alloc, now + interval,
 * interval, 0, 0, callback, p + 0x38) with now from now(); a timer is added to the current loop with mode; a held timer
 * (byte p + 0x34 set and word p + 0x30 non-zero) is released; word p + 0x30 = timer and byte p + 0x34 = 1. */
void RStartRepeatTimer(const RGuest70 *g, uint32_t p, uint32_t alloc, double interval, uint32_t mode, uint32_t callback,
                       double (*now)(void), RTimerCreate118 create, uint32_t (*current)(void), RCall8 add,
                       RCall8 release);
/* FUN_001d334e (a vector of 0x20-byte strings): reserving above 0x7ffffff elements is the length error (returns 1);
 * with capacity (word p + 8 - word p) >> 5 below n: neu = grow(p, n, begin, end); each string of the old range is
 * disposed (word of the element - 0xc), the old block freed, words p, p + 4 = neu + (end - begin & ~0x1f) and p + 8 =
 * neu + n * 0x20. Returns 0. */
int RReserveStrings(const RGuest70 *g, uint32_t p, uint32_t n, RCall8 grow, RCall8 dispose, RCall8 release);
/* FUN_000b7c66: fetch(p, scratch, scratch + 8, 'tMOV') until it returns 0 or yields no chunk; each chunk c with out
 * set: short out = word c + 0x44 != 0 and short out + 2 = vcall(c, 0x1c) != 0; then vcall(c, 0x54). With out set short
 * out + 4 = short p + 0x7a; a non-zero short p + 0x7a runs mark(p + 0x2c, 1). Returns 0. */
uint32_t RCollectMovieChunks(const RGuest70 *g, uint32_t p, uint32_t out, uint32_t scratch, RCall8 fetch,
                             RVcall75 vcall, RCall8 mark);
#endif

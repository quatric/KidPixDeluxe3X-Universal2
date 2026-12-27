#ifndef RLEAF116_H
#define RLEAF116_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-sixteenth batch: a deque push-back, a command dispatch, a glyph box table, an equal-range search over
 * pointer arrays and an ordering by a short member. */

typedef struct RRange116 {
    uint32_t lo, hi;
} RRange116;
typedef uint32_t (*RIndirect116)(uint32_t fn, uint32_t arg);

/* FUN_001b695e: the two quadwords at src are read first; grow(p, 1); the word at (word p + 0x24) + 4 = next(p); a set
 * word p + 0x18 receives the two quadwords; word p + 0x24 advances by 4; the word at that slot sets words +0x1c and
 * +0x18 and +0x20 = slot + 0x200. */
void RDequePushBack(const RGuest70 *g, uint32_t p, uint32_t src, RCall8 grow, RCall8 next);
/* FUN_001174c2: by the word at ev + 8: 'umwi' 'umwr' 'umwu' 'umwp' set short p + 0xffa6 to 1 and run a(dat), b();
 * 0x19df runs c(), 0x19e0 d(), 0x19de e(). */
void RCommandDispatch(const RGuest70 *g, uint32_t p, uint32_t ev, uint32_t dat, RCall8 a, RCall8 b, RCall8 c, RCall8 d,
                      RCall8 e);
/* FUN_00162c4d: with gAddr the global holding the table: t = word (word gAddr) + 0x104 + short p + 0x40 * 4; while the
 * short at p + 0xde is set, entries of three shorts from p + 0xe4 (the third's non-zero continues) fill four-short
 * boxes at word p + 200: x, y, x + swapped width, y + swapped height. */
void RGlyphBoxes(const RGuest70 *g, uint32_t p, uint32_t gAddr);
/* FUN_001d8342, FUN_001d84d5: equal range of the unsigned word at *word keyp in the array of pointers [first, last)
 * (binary search); lo and hi are the two partition callbacks. */
RRange116 REqualRange(const RGuest70 *g, uint32_t first, uint32_t last, uint32_t keyp, RCall8 lo, RCall8 hi);
/* FUN_0017f7a0, FUN_0017f80e: a and b both set: sa = direct(a), sb = (*pm)(b) when pm is even, or the words at pm +
 * word a - 1 and pm + word b - 1 called with a and b when odd; a < b as shorts; otherwise a unset and b set. */
int RLessByShort(const RGuest70 *g, uint32_t pm, uint32_t a, uint32_t b, RCall8 direct, RIndirect116 call);
#endif

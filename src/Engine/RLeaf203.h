#ifndef RLEAF203_H
#define RLEAF203_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-third batch: a centred item placement and a palette window teardown. */

/* FUN_0003e905: cast(obj) gives the drag record (0: nothing happens); its word +0x14 is the item and word +0x18 the
 * follow-up. The rectangle goes to rect (two words: top-left packed x|y<<16, bottom-right): the 8 bytes at userRect
 * when it is not 0, otherwise the item size (words +0x20 / +0x24 of the item) centred in the bounds (words +0x6c /
 * +0x70 of self, shorts with x in the low half). Then typeFor(doc word +8, item word +8) is stored into the new object
 * (made by make(item short +0xc, item word +8, rect, 0, item, doc); 0 stops) at short +0xc and accept(item, obj, rect0,
 * rect1, doc) must return nonzero; when it does and the follow-up is not 0 and lookup(doc word +8) is not 0,
 * attach(lookup, obj, follow) runs; finally finish(self, obj). */
void RPlaceCenteredItem(const RGuest70 *g, uint32_t self, uint32_t doc, uint32_t obj, uint32_t userRect, uint32_t rect,
                        RCall8 cast, RCall8 typeFor, RCall8 make, RCall8 accept, RCall8 lookup, RCall8 attach,
                        RCall8 finish);

typedef struct {
    RCall8 releaseInner; /* FUN_00072444(self, 0x1c) */
    RCall8 freeSlot;     /* FUN_00241eb9(word) */
    RCall8 checkPair;    /* FUN_0026717e(lo, hi) -> short */
    RCall8 disposePair;  /* FUN_002641fe(lo, hi, 1) */
    RCall8 freeArray;    /* operator delete[] */
    RCall8 tail1;        /* FUN_000757d6(self) */
    RCall8 tail2;        /* FUN_00075398(self + 0x50) */
    RCall8 tail3;        /* FUN_000754bc(self + 0x50) */
    RCall8 tail4;        /* FUN_000d0d08(self + 0x1c) */
    RCall8 tail5;        /* FUN_00005efc(self + 8) */
    RCall8 tail6;        /* FUN_00075844(self) */
    RCall8 freeSelf;     /* operator delete(self) */
    RCall8 releaseObj;   /* virtual destructor of word +0x64 (vtable slot 4) */
} RPaletteTeardownOps;
/* FUN_00073792: stores the three vtable words (+0, +8, +0x1c), destroys the object at word +0x64 (0x19 words) and
 * clears it, clears word +0x220 (when set), words +0x210..+0x218, shorts +0x6c, +0x70 and word +0x78, then, when the
 * array at word +0x20c exists: releaseInner, and for the 32 slots frees non-zero entries (word index 99 + i) and resets
 * the pair at index 0x23 + 2i to the 8 bytes at defaultPair when checkPair says so; the array is freed and cleared; the
 * six base teardown calls and the delete of self follow. */
void RPaletteWindowDestroy(const RGuest70 *g, uint32_t self, uint32_t v0, uint32_t v2, uint32_t v7,
                           uint32_t defaultPair, const RPaletteTeardownOps *ops);
#endif

#ifndef RLEAF62_H
#define RLEAF62_H
#include <stdint.h>
#include <stddef.h>
#include "RLeaf55.h"

/* Sixty-second batch: hand-ported chunked merge loop, row-start setters and record vectors; callees are passed in and
 * guest fields use memcpy at the original offsets. */

/* FUN_00180653, FUN_001808a4, FUN_0018077b, FUN_00181230 (the four differ only in the merge callee): chunk merge pass
 * over the word range [first, last) (byte offsets): while at least 2 * chunk words remain merge(first, first + 4 *
 * chunk, first + 8 * chunk, buf) runs and returns the new buf, then the tail is merged with the middle at first + 4 *
 * min(chunk, remaining). */
uint32_t RMergeChunks(int32_t first, int32_t last, uint32_t buf, int32_t chunk,
                      uint32_t (*merge)(int32_t first, int32_t mid, int32_t last, uint32_t buf));
/* FUN_00128678: stride (+0x1c of src) goes to +0x104 of dst; the row base (+0x18) moves by (short at +2 minus short at
 * +6 plus 1) * stride when the stride is negative; the base goes to +0x108 of dst and *out. */
void RRowBaseStore(uint8_t *dst, const uint8_t *src, uint32_t *out);
/* FUN_001286d2: as above but the stride goes to +0x100 and the base gets pt (low short h * 4, high short v * stride)
 * added, stored at +0x10c and in *out. */
void RRowBasePoint(uint8_t *dst, const uint8_t *src, uint32_t pt, uint32_t *out);
/* FUN_0012874c: row base as above, then plus (|short +0x122 - short +0x13a| mod ushort +0x17a) * stride and (short
 * +0x120 - short +0x138) mod ushort +0x178; returns that difference divided by the ushort at +0x178. */
int RRowBaseTiled(const uint8_t *obj, const uint8_t *src, uint32_t *out);
/* FUN_000b6cbc: push back with room check for 0x18 byte items built by construct(slot, arg) after the slot is zeroed; a
 * full vector calls grow(v, end, arg). */
void RPushBackCtor(RVec55 *v, void *arg, void (*construct)(uint8_t *slot, void *arg),
                   void (*grow)(RVec55 *v, uint8_t *end, void *arg));
/* FUN_0016b73e: empties the vector; for n != 0 begin and end become alloc(n) and cap = begin + n * 0x18. */
void RVecInit24(RVec55 *v, int n, uint8_t *(*alloc)(int n));
/* FUN_0016b79e: copy construct of a 0x18 byte record vector: dst is sized for (src.end - src.begin) / 0x18 through
 * init(dst, n), the records are copied to dst.begin and dst.end is set past them. */
void RVecCopy24(RVec55 *dst, const RVec55 *src, void (*init)(RVec55 *dst, int n));
#endif

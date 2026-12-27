#ifndef RLEAF165_H
#define RLEAF165_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf111.h"

/* Hundred-and-sixty-fifth batch: a scaled sample range clamp, a string-keyed tree lookup-or-insert and a sample chunk
 * append. Stack locals are scratch guest addresses. */

/* FUN_0021bb40: with kind word +0x54 == 2 and a target (word +0x40): lo = clamp((float)getLo(obj) - 512) * scale and hi
 * = clamp(getHi(obj) * scale) (scale the float at +0x4c, obj = word +0x3c, both clamped to unsigned like the compiler's
 * float to uint), n = min(hi - lo, 0x600) and set(target, lo * unit, n * unit) with unit = word obj + word (word obj -
 * 12) + 0x54. */
void RClampSampleRange(const RGuest70 *g, uint32_t p, RDoubleCall111 getLo, RDoubleCall111 getHi, RCall8 set);
/* FUN_0017ae0c: lower-bound search of key (a string address) in the tree of p1 (header +4, root +8; nodes: left +8,
 * right +12, key at +0x10) using cmp(a, b) (signed): when the bound is the header or key < the bound's key, a copy
 * (copy(scratch, key), word scratch + 4 = 0) is inserted with insert(p1, hint, scratch) and released with
 * dispose(scratch); returns node + 0x14. */
uint32_t RStringTreeFind(const RGuest70 *g, uint32_t p1, uint32_t key, uint32_t scratch, RCall8 cmp, RCall8 copy,
                         RCall8 insert, RCall8 dispose);
/* FUN_002008be: u = word p2 + 8 / word p1 + 0x18 chunks; growth ensure(p1, u) when word +0x28 < u + word +0x2c; a
 * zeroed 0x1c-byte chunk o = alloc(0x1c) is set up by init1 / init2(o, p1, u), checked through ok(handle(o)) (failure
 * calls fail(0xffffd591)), bound with bind(handle(o), p2), pushed with push(p1 + 0x30, scratch [holding o]) and word
 * +0x2c += u. */
void RAppendSampleChunk(const RGuest70 *g, uint32_t p1, uint32_t p2, uint32_t scratch, RCall8 ensure, RCall8 alloc,
                        RCall8 init1, RCall8 init2, RCall8 handle, RCall8 ok, RCall8 bind, RCall8 push, RCall8 fail);
#endif

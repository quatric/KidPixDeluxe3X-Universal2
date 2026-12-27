#ifndef RLEAF35_H
#define RLEAF35_H
#include <stdint.h>
#include <stddef.h>

/* Thirty-fifth batch: helpers for the groups of functions that share one body and differ only in a callee or a constant
 * (stride, command code, vtable); the callee is passed in. */

/* Vtable thunks that only store a data-relative constant: FUN_001e6038, FUN_001fa860, FUN_001fa82c, FUN_001f618e,
 * FUN_001f9080, FUN_001ff29c, FUN_001e60be, FUN_001f31aa, FUN_001f3cd6, FUN_001eccbc, FUN_001e42e2, FUN_001f6634,
 * FUN_001e4128. */
void RSetVtableThunk(void **dst, const void *vtable);
/* The same with a base call after the store (also FUN_00206fa2, FUN_001e72ee, FUN_00206f46, FUN_001f2f4c):
 * FUN_001e62e8, FUN_0020f64c, FUN_00211dc4, FUN_0020de02, FUN_0020f6ae, FUN_001e6286, FUN_0020f5ea, FUN_00207a58. */
void RSetVtableThen(void **dst, const void *vtable, void (*base)(void));
/* Erase-all over a vector {begin, end}: FUN_001afdd5, FUN_000154a7, FUN_000c87c0, FUN_0015369b, FUN_0018fb2b,
 * FUN_000701a3, FUN_00075398, FUN_00096941, FUN_000902ee, FUN_0018261d: erase(&end, &begin, tag) with copies of both
 * words, then end = begin. */
typedef struct {
    uint8_t *begin;
    uint8_t *end;
} RVecSE;
void RVecEraseAll(RVecSE *v, void (*erase)(uint8_t **end, uint8_t **begin, const void *tag), const void *tag);
/* Command record: FUN_0021f47e, FUN_0023a952, FUN_0021f566, FUN_002450b6, FUN_00245056, FUN_0024501c, FUN_0021f4b8,
 * FUN_0021f52c, FUN_0021f4f2, FUN_002450f0: builds {code (word), get(obj) (short at +4), 0 (word at +8)} and passes it
 * to post(obj, rec). Codes per member in the order listed: 5, 0x14, 2, 0x21, 0x22, 0x20, 6, 1, 0, 0x23. */
void RPostCommandRec(void *obj, uint32_t code, int16_t (*get)(void *obj),
                     void (*post)(void *obj, const uint8_t rec[12]));
/* Range skip: FUN_002031f2, FUN_00211392, FUN_002082f8, FUN_0020e9aa, FUN_0020e344, FUN_0020a5ac, FUN_0020b338,
 * FUN_0020a720, FUN_002092da: advances first by stride while next(&first, &last) reports more (strides 4, 8, 0x20, 3,
 * 0x14, 4, 4, 0x18, 0xc). Returns the final first. */
uint8_t *RSkipRangeBy(uint8_t *first, uint8_t *last, size_t stride, char (*next)(uint8_t **first, uint8_t **last));
/* Single insert of a 4 byte item at pos: FUN_001d3f08, FUN_0026ddf2, FUN_0026e248, FUN_00075612, FUN_001d8a3c,
 * FUN_0008f674, FUN_001d871c, FUN_00031968, FUN_00075a66: when pos == end and end != cap writes in place (pos non-null)
 * and advances; otherwise insertGeneric(vec, pos, item). Returns the index position of pos in the possibly reallocated
 * vector. */
typedef struct {
    uint8_t *begin;
    uint8_t *end;
    uint8_t *cap;
} RVec3;
uint8_t *RInsertAt4(RVec3 *v, uint8_t *pos, const uint32_t *item,
                    void (*insertGeneric)(RVec3 *v, uint8_t *pos, const uint32_t *item));
/* Walk and finish: FUN_00211482, FUN_0020b56c, FUN_0020ed4e, FUN_00209990, FUN_0020a106, FUN_00209c8a, FUN_00209c04:
 * runs a(&scratch, vec), advances over [begin, end) by stride (no side effect), then b(&scratch) and c(vec). */
void RWalkAndFinish(RVecSE *v, size_t stride, void (*a)(uint8_t *scratch, RVecSE *v), void (*b)(uint8_t *scratch),
                    void (*c)(RVecSE *v));
/* Vector reserve (also the longer forms FUN_0020b898, FUN_0020b16c, FUN_0020ae26, FUN_00209f1c, strides 4, 0x18, 4, 0xc
 * with limits 0x3fffffff, 0xaaaaaaa, 0x3fffffff, 0x15555555): FUN_001d3cf2, FUN_001d811a, FUN_0009036c, FUN_001d87c8,
 * FUN_001d88a2, FUN_000b5146, FUN_0014fb54: for n above max returns -1 (the original throws length_error); when the
 * capacity (in items of stride) is below n allocates with relocate(vec, n, begin, end), frees the old block, and sets
 * begin, end (same used length) and cap = begin + n * stride. Strides 4 (limit 0x3fffffff) and 8 (limit 0x1fffffff). */
int RVectorReserveWith(RVec3 *v, size_t n, size_t stride, size_t max,
                       uint8_t *(*relocate)(RVec3 *v, size_t n, uint8_t *begin, uint8_t *end),
                       void (*release)(uint8_t *block));
/* Destructors of the kind (also FUN_001da08a, FUN_001dab80, FUN_001abd88 with other member slots) FUN_00246d36,
 * FUN_00099386, FUN_00166e34, FUN_001ae608, FUN_001ac37e, FUN_0021e440, FUN_00150916: store the vtable, release the
 * owned member with releaseMember when set, run base(obj), free the object. */
void RDestroyOwned(void *obj, void **member, void (*releaseMember)(void *m), void (*base)(void *obj),
                   void (*freeObj)(void *obj));
#endif

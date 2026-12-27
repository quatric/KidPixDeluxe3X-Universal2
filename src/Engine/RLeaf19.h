#ifndef RLEAF19_H
#define RLEAF19_H
#include <stdint.h>
#include <stddef.h>

/* Nineteenth batch: vector erase and resize instances, call-around wrappers and small predicates; callees are passed
 * in. FUN_002748d6 is RUninitCopyGuarded (0x18 byte items). */

/* FUN_0020904a (0xc byte items), FUN_0021131a (8 byte items): erase of one item: moves the tail down when pos + stride
 * is not the end, then shrinks the end by one item. Returns pos. */
uint8_t *RVectorEraseStride(uint8_t **end, uint8_t *pos, size_t stride,
                            void (*move)(uint8_t *from, uint8_t *to, uint8_t *dst));
/* FUN_0020334e (4 byte items), FUN_0020949c (0x20), FUN_0020b5ac (4): erase of the range [first, last): moves the tail
   down with move(last, end, first), destroys the vacated items, then shrinks the end by the number of removed items;
   returns first. */
uint8_t *RVectorEraseRange(uint8_t **end, uint8_t *first, uint8_t *last, size_t stride,
                           uint8_t *(*move)(uint8_t *last, uint8_t *end, uint8_t *first),
                           void (*destroy)(uint8_t *from, uint8_t *to));
/* FUN_00203732: resize to n: when n is below the current size erases the tail, otherwise inserts n - size copies of the
 * value at the end. */
void RVectorResize(size_t size, size_t n, void (*eraseTail)(void), void (*insertFill)(size_t count));
/* FUN_00212d40: ordering of two keys: when same(a, b) the order is by the word at +8, otherwise by fallback(a, b). */
int RKeyLess(const uint8_t *a, const uint8_t *b, char (*same)(const uint8_t *a, const uint8_t *b),
             int (*fallback)(const uint8_t *a, const uint8_t *b));
/* FUN_00245478 and FUN_0021e3f4: runs base(obj, v) then a() when v is nonzero, else b(). */
void RBaseThenEither(void *obj, int v, void (*base)(void *obj, int v), void (*a)(void), void (*b)(void));
/* FUN_0023ea6d: around a call: set(0), increment the short at +0x4e of the object, get() and use(result, 0), decrement
 * the short, set(). */
void RAroundBusyCount(uint8_t *obj, void (*set)(int v), void *(*get)(void), void (*use)(void *r, int v));
/* FUN_001f3c60: reserves n slots (reserve(owner + 0x24, n)), then pushes n default entries {1, 0 at +0x14} with push,
 * and sets the byte at +0x20 to 1. */
void RPushDefaults(uint8_t *owner, int n, void (*reserve)(uint8_t *at, int n),
                   void (*push)(uint8_t *at, const uint32_t entry[6]));
/* FUN_00215eba: both a() and (when it passes) b(obj + 0x80) hold. */
int RBothHold(char (*a)(void), char (*b)(void));
/* FUN_0023db82: for a code whose second byte is 2 and first byte is '.', sets the short at +0x7c to 1; otherwise runs
 * fallback(obj, code). */
void RDotCode(uint8_t *obj, const uint8_t code[2], void (*fallback)(uint8_t *obj, const uint8_t code[2]));
/* FUN_002393b8: looks the high half of v up; when it is non-null and found stores the low 16 bits of find(handle, (v -
 * 1) * 0x10000) in *out and returns the lookup result, else stores 0xffff and returns 0. */
uint32_t RLookupHigh(uint32_t v, uint16_t *out, uint32_t (*lookup)(uint32_t *handle, uint32_t high),
                     uint32_t (*find)(uint32_t handle, uint32_t arg));
/* FUN_001e6a58: runs call over a block of `scale` sized units: the in value is *value / scale, the out value is result
 * * scale. */
void RScaledBlockCall(const uint32_t *obj, uint32_t *value, uint32_t extra,
                      void (*call)(uint32_t *block, uint32_t *flags));
/* FUN_00010140: when test() is nonzero runs a(obj) then b(). */
void RIfTestedRun(void *obj, short (*test)(void), void (*a)(void *obj), void (*b)(void));
/* FUN_000c2008: when the word at +0x40 is nonzero releases it with release(get(), word, 0); then clears the short at
 * +0x34. */
void RReleaseWordThenClear(uint8_t *obj, void *(*get)(void), void (*release)(void *h, uint32_t word, int flag));
#endif

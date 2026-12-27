#ifndef RLEAF29_H
#define RLEAF29_H
#include <stdint.h>
#include <stddef.h>

/* Twenty-ninth batch: strided vector helpers, entry loops, field initialisers and small setters; callees are passed in.
 */

/* FUN_000327fa: stores v in the short at +0x8e + index * 2. */
void RSetShortAt(uint8_t *obj, int index, int16_t v);
/* FUN_0004d456: as RForEachEntryCall with two arguments: for each of the short count at +0x90 entries (0xb8 apart)
 * whose handle word at +0x98 resolves, runs call(target, b, c). Returns 1. */
int RForEachEntryCall2(const uint8_t *obj, const uint8_t *base, uint32_t b, uint32_t c, void *(*resolve)(uint32_t h),
                       void (*call)(void *target, uint32_t b, uint32_t c));
/* FUN_00076766: when the word at +0x58 is set runs a(h) and b(h) for v == 0, else c(h); then stores v in the short at
 * +0x7a. */
void RToggleHandleAndStore(uint8_t *obj, int16_t v, void (*a)(uint32_t h), void (*b)(uint32_t h),
                           void (*c)(uint32_t h));
/* FUN_00082318: runs call(obj, 0) then refresh(word at +0x64, 0, 0, 0). */
void RCallThenRefresh(uint8_t *obj, void (*call)(uint8_t *obj, int z),
                      void (*refresh)(uint32_t h, int a, int b, int c));
/* FUN_000b50d2: copies the 8 byte items [first, last) into the block p = alloc() (skipping null slots) and returns p.
 */
uint8_t *RAllocCopy8(const uint8_t *first, const uint8_t *last, uint8_t *(*alloc)(void));
/* FUN_001d1dc0: as above for 0xc byte items with ctor(dst, src). */
uint8_t *RAllocConstruct12(const uint8_t *first, const uint8_t *last, uint8_t *(*alloc)(void),
                           void (*ctor)(uint8_t *dst, const uint8_t *src));
/* FUN_000d6754 (0x10 byte items), FUN_0016ba6c and FUN_0016d982 (0xc byte items), and the same body over other strides:
 * FUN_0016a192, FUN_001d21da, FUN_00274c5c, FUN_0016dbfa, FUN_00098108 push: when end == cap grows, else constructs at
 * end (when non-null) and advances by stride. */
typedef struct {
    uint8_t *begin;
    uint8_t *end;
    uint8_t *cap;
} RVecStride;
void RPushBackStride(RVecStride *v, size_t stride, const uint8_t *item,
                     void (*grow)(RVecStride *v, const uint8_t *item),
                     void (*construct)(uint8_t *at, const uint8_t *item));
/* FUN_0016d56e (stride 8), FUN_00061fb8 (stride 2), FUN_0018a052 (stride 0xc) and the same body over other strides:
 * FUN_0016b73e, FUN_002741fa, FUN_000a4d80, FUN_000e22e4, FUN_00275362, FUN_00141400, FUN_00273820: zeroes the vector
 * and, for n != 0, allocates begin = alloc(n), end = begin, cap = begin + n * stride. */
void RInitVectorN(RVecStride *v, size_t n, size_t stride, uint8_t *(*alloc)(size_t n));
/* FUN_000e2346 and FUN_000a4de2 (the same body over another prepare): runs prepare(vec, n), fills n words with *value
 * and sets end = begin + n * 4. */
typedef struct {
    uint32_t *begin;
    uint32_t *end;
} RWordVec;
void RResizeFillWords(RWordVec *v, size_t n, const uint32_t *value, void (*prepare)(RWordVec *v, size_t n));
/* FUN_000c1a18: when v differs from the short at +0x58 stores it and, with the word at +0x40 set and get() non-null,
 * runs set(it, word, short). */
void RSetShortNotify(uint8_t *obj, int16_t v, void *(*get)(void), void (*set)(void *it, uint32_t w, int16_t v));
/* FUN_0012f29a: clears the short at +0x120, sets the short at +0x122 to 1, runs init(obj + 0x124) and tail(). */
void RResetPairThenTail(uint8_t *obj, void (*init)(uint8_t *at), void (*tail)(void));
/* FUN_00138df4: moves the rect shorts (+0x64, +0x68 across by dx, +0x66, +0x6a down by dy) by the delta from the
 * position {short +0x20, short +0x22} to p, then runs place(obj, x, y) and notify(obj, lo, hi, extra). */
void RMoveRectByPoint(uint8_t *obj, uint32_t p, uint32_t extra, void (*place)(uint8_t *obj, int x, int y),
                      void (*notify)(uint8_t *obj, int lo, int hi, uint32_t extra));
/* FUN_0014214c: clears the control record: words at +0, +4, +0x68, +0x6c, +0x74, +0x78, +0x80..+0x8c, bytes +0x70 and
 * +0x7c, shorts +0x90 and +0x92 set to 1 and the word at +0x94 set to 0x1e. */
void RInitControlRecord(uint8_t *rec);
/* FUN_0018a5d2: walks the circular list after the sentinel and runs apply(conv(node value at +8), 1) for each node. */
typedef struct RListNode {
    struct RListNode *next;
    struct RListNode *prev;
    uint32_t value;
} RListNode;
void RForEachListValue(RListNode *sentinel, uint32_t (*conv)(uint32_t v), void (*apply)(uint32_t h, int one));
/* FUN_001833b4: stores v in big-endian byte order at p + 2. */
void RStoreBE32At(uint8_t *p, uint32_t v);
/* FUN_001d6b0c: reads n = (flag ? 4 : 3) bytes with read(src, &val, n); on success copies the three low bytes to out
 * and sets out[3] to the high byte (flag) or 0xff. Returns the read status. */
int RReadRgba(const void *src, uint8_t out[4], int flag, int (*read)(const void *src, uint32_t *val, int n));
/* FUN_001d8d32: true when *key equals the word at +4 and check(key) is zero. */
int RKeyMatchesAndClear(const uint8_t *obj, const int32_t *key, char (*check)(const int32_t *key));
/* FUN_001e6a0c: passes a zeroed 16 byte record as the last argument of call. */
void RCallWithZeroRecord(uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                         void (*call)(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t rec[4]));
/* FUN_001ef886: for each 12 byte entry {key, fn, ctx} of the table [begin, end) whose key equals k runs fn(ctx, word at
 * +4, k, a, b). */
typedef struct {
    uint32_t key;
    void (*fn)(uint32_t ctx, uint32_t owner, uint32_t k, uint32_t a, uint32_t b);
    uint32_t ctx;
} RHandlerEntry;
void RDispatchHandlers(const RHandlerEntry *begin, const RHandlerEntry *end, uint32_t owner, uint32_t k, uint32_t a,
                       uint32_t b);
/* FUN_001f3082: with a zero first argument clears the word at +0x78 and runs reset(); otherwise sets byte +0x7c, word
 * +0x78 = 2, words +0x80 and +0x84, runs run(obj, 0) and clears the byte. */
void RSetPendingRequest(uint8_t *obj, uint32_t a, uint32_t b, void (*reset)(void), void (*run)(uint8_t *obj, int z));
/* FUN_001fa1b4: fills the word at +0x11c with make() when it is zero, then runs tail(). */
void RLazyWordThenTail(uint8_t *obj, uint32_t (*make)(void), void (*tail)(void));
/* FUN_002041c4: true when the word at +0x1c0 is below limit and check(*key) is zero. */
int RBelowLimitAndClear(const uint8_t *obj, const uint32_t *key, uint32_t limit, char (*check)(uint32_t key));
/* FUN_001e964e: runs a() when the byte at +0x308 is zero, then b(). */
void RUnlessByteThenTail(const uint8_t *obj, void (*a)(void), void (*b)(void));
#endif

#ifndef RLEAF30_H
#define RLEAF30_H
#include <stdint.h>
#include <stddef.h>

/* Thirtieth batch: handler tables, flag setters, guarded releases and small forwards; callees are passed in. */

/* FUN_002064b0: true when a(obj + 0x14) is non-zero, b(obj + 0x15c) is zero and the byte at +0x218 is set. */
int RAllChecksPass(const uint8_t *obj, char (*a)(const uint8_t *at), char (*b)(const uint8_t *at));
/* FUN_00209520: passes the begin and end words of the vector to call(vec, begin, end). */
void RCallWithRange(void **vec, void (*call)(void **vec, void *begin, void *end));
/* FUN_0020b0c8 (0x18 byte stride), FUN_0020b7fa (4 byte stride) and the same body over other strides: FUN_0020a36a,
 * FUN_0020e59c, FUN_0020ad80, FUN_00209e78, FUN_0021165e, FUN_0020f308: push_back: when end == cap grows, else
 * constructs at end and advances it. */
typedef struct {
    uint8_t *begin;
    uint8_t *end;
    uint8_t *cap;
} RVecNC;
void RPushBackNoCheck(RVecNC *v, size_t stride, const uint8_t *item, void (*grow)(RVecNC *v, const uint8_t *item),
                      void (*construct)(RVecNC *v, uint8_t *at, const uint8_t *item));
/* FUN_0020e6a2: when the byte at +0x18 and the handle word at +0x14 are set runs release(obj, handle) and clears the
 * word. */
void RReleaseOwnedHandle(uint8_t *obj, void (*release)(uint8_t *obj, uint32_t h));
/* FUN_00211216: runs fn(ctx, a, b, c, d, e) for each {fn, ctx} entry of [begin, end); returns 0. */
typedef struct {
    void (*fn)(void *ctx, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
    void *ctx;
} RCallEntry;
int RRunCallEntries(const RCallEntry *begin, const RCallEntry *end, uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                    uint32_t e);
/* FUN_002145c8: when the signed word at +0x5c is not negative runs first(obj) and second(obj); clears bit 1 of the word
 * at +0x60. */
void RTeardownClearBit(uint8_t *obj, void (*first)(uint8_t *obj), void (*second)(uint8_t *obj));
/* FUN_002167fc: stores fn in the slot when it is empty; returns 1. */
int RSetDefaultHandler(void (**slot)(void), void (*fn)(void));
/* FUN_00218e82: the inverse of call(). */
int RNotCall(unsigned char (*call)(void));
/* FUN_0021c3f4: runs call() for a zero argument; returns 0. */
int RCallIfZero(int v, void (*call)(void));
/* FUN_0021e12a: runs a() when v is 1, else b(). */
void RChooseCall(int v, void (*a)(void), void (*b)(void));
/* FUN_0021fbbe: base(obj, v), then after() when v is non-zero. */
void RBaseThenIf(void *obj, int v, void (*base)(void *obj, int v), void (*after)(void));
/* FUN_0023ca36: stores v at +0x128, runs set(obj, byte at +0x124 != 0 && v != 0) and copies 1 or 2 to +0x14c for v of 1
 * or 2. */
void RSetModeWord(uint8_t *obj, uint32_t v, void (*set)(uint8_t *obj, int on));
/* FUN_00247954: the width of the shorts pair (end - start) at +0x62 + 2 * index and +0x60 + 2 * index of the record. */
int RPairWidth(const uint8_t *rec, uint16_t index);
/* FUN_00253f28: runs prep(obj) and returns the word at +0x18. */
uint32_t RPrepThenWord(uint8_t *obj, void (*prep)(uint8_t *obj));
/* FUN_00269552: when cb is set and cb(0, 0, 0, arg) is non-zero sets byte +0x119; otherwise clears it, sets byte +0x118
 * and runs fallback(obj). */
void RCheckCallbackFlag(uint8_t *obj, short (*cb)(int a, int b, int c, uint32_t arg), uint32_t arg,
                        void (*fallback)(uint8_t *obj));
/* FUN_0023845e: runs call(obj) then tail(). */
void RCallThenTail(void *obj, void (*call)(void *obj), void (*tail)(void));
/* FUN_0024c9b8: first = swap(v)-keyed query(obj, v swapped by halves); with a zero flag returns when the short at +0x22
   is zero, with a non-zero flag when it is non-zero; otherwise stores r = act(obj, flag, first) in the short and runs
   tail() when r is zero. */
void RToggleShortState(uint8_t *obj, int flag, uint32_t v, uint32_t (*query)(uint8_t *obj, uint32_t swapped),
                       short (*act)(uint8_t *obj, int flag, uint32_t first), void (*tail)(void));
#endif

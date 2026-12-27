#ifndef RLEAF27_H
#define RLEAF27_H
#include <stdint.h>
#include <stddef.h>

/* Twenty-seventh batch: per-entry call loops, cached getters, event attribute handlers, a vector push and small
 * setters; callees are passed in. */

/* FUN_0004d3c0: for each of the short count at +0x90 entries (0xb8 bytes apart, starting at base) whose handle word at
 * +0x98 is set and resolves to a target runs call(target, a, b, c, d); returns 1. */
int RForEachEntryCall(const uint8_t *obj, const uint8_t *base, uint32_t a, uint16_t b, uint32_t c, uint32_t d,
                      void *(*resolve)(uint32_t h),
                      void (*call)(void *target, uint32_t a, uint16_t b, uint32_t c, uint32_t d));
/* FUN_0007260c: with a non-zero id, runs hit(item, 3) for each item in [begin, end) other than self whose short at
 * +0x166 equals id and short at +0x180 is non-zero. */
void RNotifyMatchingItems(uint8_t *const *begin, uint8_t *const *end, uint8_t *self, int id,
                          void (*hit)(uint8_t *item, int what));
/* FUN_0009681e: releases the object in the slot with release(it) when set and clears the slot. */
void RReleaseVirtualSlot(void **slot, void (*release)(void *it));
/* FUN_000b8b5c: unless the short at +0x10 is -1 stores v there and, when want and the word at +0xc are set, runs
 * notify(). */
void RSetShortUnlessLocked(uint8_t *obj, int16_t v, int want, void (*notify)(void));
/* FUN_000c20fa: caches get(word at +0x40) in the short at +0x4c the first time (marking +0x4e) and returns the cached
 * short. */
int16_t RCachedShort(uint8_t *obj, int16_t (*get)(uint32_t h));
/* FUN_000c6f1c: true when call() returns 2. */
int RResultIsTwo(int (*call)(void));
/* FUN_000d2bce: with the short 0x58 at +0x3dc runs alt(); otherwise run(word at +0x58, 2, 0, flag ? 2 : 3). */
void RModeOrRun(const uint8_t *obj, int flag, void (*alt)(void), void (*run)(uint32_t h, int a, int b, int c));
/* FUN_000e2cba: first index below count whose item string parses (atoi) to key, or 3 when none. */
int RFindIndexByNumber(int count, int key, const char *(*str)(int index));
/* FUN_00138122: when the deadline word at +0xf4 is before now() runs act(obj, p), stores the low and high shorts of p
 * at +0x20 and +0x22 and sets the deadline to now() + 100. */
void RThrottledAct(uint8_t *obj, uint32_t p, uint32_t (*now)(void), void (*act)(uint8_t *obj, uint32_t p));
/* FUN_001420c8: when the short at +0xfa4 is non-zero decrements it, runs refresh(obj) and returns 0, otherwise
 * returns 2. */
int RDecrementThenRefresh(uint8_t *obj, void (*refresh)(uint8_t *obj));
/* FUN_001507c2: stores 1 in the short at +0x18 of the target when *flag is 1. */
void RFlagToShort(const int32_t *flag, uint8_t *target);
/* FUN_0016d982: push_back of a 0xc byte item: when end == cap runs grow(vec, item), else constructs in place with
 * construct(end, item) (when end is non-null) and advances end by 0xc. */
typedef struct {
    uint8_t *begin;
    uint8_t *end;
    uint8_t *cap;
} RVec12;
void RPushBack12(RVec12 *v, const uint8_t *item, void (*grow)(RVec12 *v, const uint8_t *item),
                 void (*construct)(uint8_t *at, const uint8_t *item));
/* FUN_0017e552: p = find(a, b); when found stores it in *slot and calls act(p); returns whether it was found. */
int RAdoptFound(void **slot, void *a, void *b, void *(*find)(void *a, void *b), void (*act)(void *p));
/* FUN_001ee19a: code 64000 copies 0xc bytes from in to +0x110; code 0xfa03 stores *in at +0x150; other codes return
 * base(); else 0. */
int RSetAttr(uint8_t *obj, int code, const uint8_t *in, int (*base)(void));
/* FUN_001eaee8: for code 0xfa01 with sub 1 stores 4 in *size and 1 in *flag and returns 0; otherwise returns base(). */
int RAttrInfo(int code, int sub, uint32_t *size, uint8_t *flag, int (*base)(void));
/* FUN_001f2c08: with a non-null target and a non-zero last argument returns call(), else -50. */
int RGuardedTargetCall(const void *target, uint32_t last, int (*call)(void));
/* FUN_001d61c5: for a record whose first word is 'MRCK' returns the short at +0x14, else 0. */
int16_t RRecordShort(const uint32_t *rec);
/* FUN_00182fe8: copies the 0x40 byte state record: 0xc bytes at +4, words at +0x10, +0x14, short at +0x18, subCopy(dst
 * + 0x1c, src + 0x1c), words +0x2c, +0x30, +0x34, +0x3c. */
uint8_t *RCopyStateRecord(uint8_t *dst, const uint8_t *src, void (*subCopy)(uint8_t *dst, const uint8_t *src));
#endif

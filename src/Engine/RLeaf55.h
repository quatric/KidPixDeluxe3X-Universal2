#ifndef RLEAF55_H
#define RLEAF55_H
#include <stdint.h>
#include <stddef.h>

/* Fifty-fifth batch: hand-ported indexed setters, selector guards and push-back with room check; callees are passed in
 * and guest fields use memcpy at the original offsets. */

/* FUN_000327ba: -1 for an index of 4 or more, else the short at +0x86 + idx * 2. FUN_000327dc: the same slot is set to
 * v (only for idx below 4). */
int RGetShortSlot4(const uint8_t *obj, int16_t idx);
void RSetShortSlot4(uint8_t *obj, int16_t idx, uint16_t v);
/* Push back with a room check: FUN_000622f2 (2 byte items), FUN_00096f5e (0x50 byte items), FUN_001640bc (8 byte
 * items), FUN_001413ba (0xc byte items) and FUN_0016b48e (0x18 byte items): when end equals cap grow(vec, end, item)
 * runs, else the item is copied at end and end advances by size. */
typedef struct {
    uint8_t *begin;
    uint8_t *end;
    uint8_t *cap;
} RVec55;
void RPushBackRoom(RVec55 *v, const void *item, size_t size, void (*grow)(RVec55 *v, uint8_t *end, const void *item));
/* FUN_000878c0: runs call() when sel is -2 and the word at +200 is set. */
void RIfSelMinusTwoWordSet(const uint8_t *obj, int sel, void (*call)(void));
/* FUN_00088caa, FUN_0008a1f8: runs call() when sel is -2 and the rect (shorts left +0xa0, top +0xa2, right +0xa4,
 * bottom +0xa6) is non-empty. */
void RIfSelMinusTwoRect(const uint8_t *obj, int sel, void (*call)(void));
/* FUN_0003f548: for sel -2 runs call(word at +0xcc) and clears the word at +0x2c. */
void RIfSelMinusTwoRelease(uint8_t *obj, int sel, void (*call)(uint32_t h));
/* FUN_000c6304: false unless both strings are set and equal, then the second comparison returns zero. FUN_000c87fc is
 * the inverse form: true unless both strings are set and equal, then the second comparison is non-zero. */
int RStringsThenCmp(const char *a, const char *b, int (*cmp)(void));
int RStringsThenCmpNot(const char *a, const char *b, int (*cmp)(void));
/* FUN_000b77e8: when the short at +0x78 is set it is cleared and call() runs; returns 0. */
int RClearShort78Then(uint8_t *obj, void (*call)(void));
/* FUN_0008baf8: when *slot is set runs first(*slot), second(*slot) and clears the slot. */
void RTwoReleaseClear(uint32_t *slot, void (*first)(uint32_t h), void (*second)(uint32_t h));
#endif

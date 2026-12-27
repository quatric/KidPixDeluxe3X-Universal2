#ifndef RLEAF67_H
#define RLEAF67_H
#include <stdint.h>
#include <stddef.h>

/* Sixty-seventh batch: hand-ported counted release, vector queries, string and block copies and notify helpers; callees
 * are passed in and guest fields use memcpy at the original offsets. */

/* FUN_000a6b86: a non-null record {a, b, short count at +8} loses one reference; reaching 0 runs release(b, a); the
 * record is freed either way. */
typedef struct {
    uint32_t a;
    uint32_t b;
    int16_t count;
} RRef67;
void RDropRef67(RRef67 *r, void (*release)(uint32_t b, uint32_t a));
/* FUN_000b9ade: runs call(word at +0xc, obj) when that word is set. */
void RCallWithSelf(uint8_t *obj, void (*call)(uint32_t w, uint8_t *obj));
/* FUN_000c5f88: zeroes the shorts at +0x100 and +0x102, the colour at +0x104 (alpha bit rule keeps a zero colour zero),
 * the word at +0x108 and the byte at +0. */
void RZeroColorFields(uint8_t *obj);
/* FUN_000ea8f6: after prepare(obj) returns (word at +0x4c - word at +0x48) / 0x18. FUN_000ea872: the word at begin + 4
 * + idx * 0x18 through rd(addr) when idx is below that count, else 0. FUN_000ea91e: call() for idx below the count,
 * else 0. */
uint32_t RRecCount24(const uint8_t *obj, void (*prepare)(const uint8_t *obj));
uint32_t RRecWordAt(const uint8_t *obj, uint32_t idx, void (*prepare)(const uint8_t *obj),
                    uint32_t (*rd)(uint32_t addr));
uint32_t RRecCallAt(const uint8_t *obj, uint32_t idx, void (*prepare)(const uint8_t *obj), uint32_t (*call)(void));
/* FUN_001833c8: copies s to dst when its length (as a short) is below 0x1f. */
void RCopyShortName(char *dst, const char *s);
/* FUN_0014ca40: for n > 0 moves n bytes from base[*off] + start (host base pointer) to dst; returns 0. */
uint32_t RMoveFromOffset(int start, size_t n, void *dst, const uint8_t *const *base, const int *off);
/* FUN_000c3218 (notifyOff 0x40), FUN_000c4682 (notifyOff 0x3c): stores the two words at pt into +0x20 and +0x24, then a
 * non-zero word at notifyOff runs notify(getter(), word, pt). */
void RStorePairNotify(uint8_t *obj, const uint32_t pt[2], size_t notifyOff, uint32_t (*getter)(void),
                      void (*notify)(uint32_t g, uint32_t w, const uint32_t *pt));
/* FUN_000c3572: call(word at +0x40) when that word is set, else 0. */
uint32_t RCallIfWord40(const uint8_t *obj, uint32_t (*call)(uint32_t w));
/* FUN_00152bc4: sets the short at +0x26, with the short at +0x24 zero enter() runs before and leave() after run(arg);
 * the short at +0x26 is cleared again. */
void RGuardedRun67(uint8_t *obj, void *arg, void (*enter)(void), void (*leave)(void), void (*run)(void *arg));
#endif

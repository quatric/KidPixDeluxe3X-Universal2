#ifndef RLEAF25_H
#define RLEAF25_H
#include <stdint.h>
#include <stddef.h>

/* Twenty-fifth batch: slot swaps, list and array finds, string duplication, event-tag getters and small state setters;
 * callees are passed in. */

/* FUN_0000e034: true when call() returns non-zero. */
int RShortNonZero(short (*call)(void));
/* FUN_00063000: with both indices below 6 and both slot words at +0x98 + 4 * index non-zero swaps them, then calls
 * refresh(slot[a], 0) and finish(). */
void RSwapSlotWords(uint8_t *obj, unsigned a, unsigned b, void (*refresh)(uint32_t h, int z), void (*finish)(void));
/* FUN_00076412: when the word at +0x1c is set runs release(word); clears the short at +0x1a, sets byte +0xc0 of the
 * target to 1 and calls show(target, 1, 0). */
void RClosePanel(uint8_t *obj, uint8_t *target, void (*release)(uint32_t h),
                 void (*show)(uint8_t *target, int a, int b));
/* FUN_000b3820: record {handle, extra}: when the handle is set runs release(handle, extra) and clears it. */
typedef struct {
    void *handle;
    uint32_t extra;
} RHandleRec;
void RReleaseHandleRec(RHandleRec *r, void (*release)(void *handle, uint32_t extra));
/* FUN_000c0ca4: calls fn(items[i]) for i < the short count at +0x4c. */
void RForEachCounted(const uint8_t *obj, void *const *items, void (*fn)(void *item));
/* FUN_000c5b24: stores v at +0x3c with the shorts +0x16 = (v != 0), +0x48 = (v == 0); when +0x16 is clear and the word
   at +0x40 and short at +0x4a are set releases the word and clears the short; then clears the short at +0x36 when
   attach(get(1), v, 0, 0) returns 0. */
void RSetOwnerWord(uint8_t *obj, uint32_t v, void (*release)(uint32_t h), uint32_t (*get)(int one),
                   short (*attach)(uint32_t g, uint32_t v, int a, int b));
/* FUN_0014b0d5: duplicates a C string with alloc(len + 1); null in gives null. */
char *RStrDupWith(const char *s, void *(*alloc)(size_t n));
/* FUN_00160290: returns the first node from head (following next) whose short id equals id, or null. */
void *RFindNodeById(void *head, int id, int (*idOf)(const void *node), void *(*next)(const void *node));
/* FUN_0018f502: first item of count items whose first short equals key, or null. */
int16_t *RFindShortItem(int16_t *const *items, int count, int16_t key);
/* FUN_001e7c94: the first word behind the pointer, or 0 when it is null. */
uint32_t RDerefOrZero(const uint32_t *p);
/* FUN_001ed370 and FUN_001ecd30 (the same body): tag 'tmsc' stores get() in *out, tag 'ucfg' stores byte 0; any other
 * tag returns -50, else 0. */
int RGetByTag(uint32_t tag, void *out, uint32_t (*get)(void));
/* FUN_001f4e96: code 0x1a stores the word at +0x124 in *out; code 64000 with sub 1 copies the 8 bytes at +0x11a into
 * out; other codes return base(); else 0. */
int RGetAttr(const uint8_t *obj, int code, int sub, void *out, int (*base)(void));
/* FUN_00170cb8: clears the short at +0xa2 and calls reset(obj, 0, 0, 0); returns 0. */
int RClearAndReset(uint8_t *obj, void (*reset)(uint8_t *obj, int a, int b, int c));
/* FUN_0017e70e: when the byte at +0x20 is set clears it and runs a(obj), b(). */
void RClearFlagThenTwo(uint8_t *obj, void (*a)(uint8_t *obj), void (*b)(void));
/* FUN_001d7ce0: a null key clears the cached word at +0x38 (slot); a key differing from the cached one's first word
 * replaces the slot with make(key). */
void RCacheByKey(uint32_t **slot, const uint32_t *key, uint32_t *(*make)(const uint32_t *key));
#endif

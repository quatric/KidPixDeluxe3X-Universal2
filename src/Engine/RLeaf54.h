#ifndef RLEAF54_H
#define RLEAF54_H
#include <stdint.h>
#include <stddef.h>

/* Fifty-fourth batch: hand-ported call compositions and temporary scopes; callees are passed in and guest fields use
 * memcpy at the original offsets. */

/* FUN_0008d856: the handle at +0x1f8: fn(handle + 0xb8, 0) then fn(handle, 0); the short at +0x22e is cleared. */
void RClearTwoAt1f8(uint8_t *obj, void (*fn)(uint32_t h, int v));
/* FUN_000a1bce, FUN_0015161a, FUN_00190432: init(tmp), r = use(tmp), fini(tmp); returns r. */
int RWithTemp54(void *tmp, void (*init)(void *tmp), int (*use)(void *tmp), void (*fini)(void *tmp));
/* FUN_00136494: first(); second(); returns 1. */
int RTwoCallsReturnOne(void (*first)(void), void (*second)(void));
/* FUN_00164f9c: first(obj); second(obj); returns obj. */
void *RTwoCallsReturnObj(void *obj, void (*first)(void *obj), void (*second)(void *obj));
/* FUN_001b9fe2, FUN_0024254e: first(a) then second(b). */
void RFirstThenSecond(uint32_t a, uint32_t b, void (*first)(uint32_t a), void (*second)(uint32_t b));
/* FUN_001edf28: first(obj); release(word at +0x128); the word is cleared. */
void RReleaseClearAt128(uint8_t *obj, void (*first)(uint8_t *obj), void (*release)(uint32_t h));
/* FUN_001f7db4: runs call(), copies the ten words of src to dst and runs call2(). */
void RCopyTenAfter(const uint32_t *src, uint32_t *dst, void (*call)(void), void (*call2)(void));
/* FUN_0020f428: second(p, first(p, q)). */
void RComposeKeepFirst(uint32_t p, uint32_t q, uint32_t (*first)(uint32_t p, uint32_t q),
                       void (*second)(uint32_t p, uint32_t v));
/* FUN_00233a5b: first(0); 0x2a37 when second() is non-zero, else 0. */
uint32_t RErrIfSecond(void (*first)(int v), int (*second)(void));
/* FUN_00241ce1: second(first(), a, b). */
uint32_t RComposeTwoArgs(uint32_t a, uint32_t b, uint32_t (*first)(void),
                         uint32_t (*second)(uint32_t v, uint32_t a, uint32_t b));
/* FUN_00260760: the four bytes of v (low byte first) as floats divided by 255. */
void RColorBytesToFloats(uint32_t v, float *out);
/* FUN_000c0250, FUN_000c0292: second(first(), a, b, 0). */
void RCallOnGot(uint32_t a, uint32_t b, uint32_t (*first)(void),
                void (*second)(uint32_t g, uint32_t a, uint32_t b, int z));
/* FUN_00136024: sync(); stores make(short at +0xee) at +0x110. */
void RStoreMadeAt110(uint8_t *obj, void (*sync)(void), uint32_t (*make)(int v));
#endif

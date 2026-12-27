#ifndef RLEAF42_H
#define RLEAF42_H
#include <stdint.h>
#include <stddef.h>

/* Forty-second batch: shared-body groups over window scans, rect guards and one-line dispatchers; callees are passed
 * in. */

/* Last matching window: FUN_0024e2f2, FUN_0024e354: walks the window list; each window's object (lookup(w), may be
 * null) is kept as the result when hasFlag(obj, flag) is non-zero and active(obj) is non-zero; the last such object is
 * returned. Flags 0x10 and 0x20. */
void *RLastMatchingWindow(void *firstWindow, void *(*next)(void *w), void *(*lookup)(void *w),
                          int16_t (*hasFlag)(void *obj, int flag), int16_t (*active)(void *obj), int flag);
/* Rect guard: FUN_00244f51, FUN_0024444e: when left < right and top < bottom (rect words 0..3) returns fn(h, 1, rect);
 * otherwise clears the error word and returns 0. */
uint32_t RNonEmptyRectCall(uint32_t h, const int32_t *rect,
                           uint32_t (*fn)(uint32_t h, uint32_t one, const int32_t *rect), uint32_t *errOut);
/* Forward to list: FUN_0017cfc4, FUN_0017ebea: a non-zero list runs add(list + 4, &p). */
void RAddToListIf(uint32_t p, uint32_t list, void (*add)(uint32_t listAt, uint32_t *item));
/* Pick by flag: FUN_001b83e4, FUN_00158dee: runs whenSet when the flag byte is non-zero, else whenClear. */
void RRunByFlag(uint8_t flag, void (*whenSet)(void), void (*whenClear)(void));
/* Nested call returning zero: FUN_00169422, FUN_0023e267: second(first()) then 0. */
int RComposeReturnZero(uint32_t (*first)(void), void (*second)(uint32_t v));
/* Virtual call on a found object: FUN_0021699d, FUN_00216982: runs call(obj) when find() gives a non-null object
 * (vtable slots 0x28 and 0x2c). */
void RCallIfFound(void *(*find)(void), void (*call)(void *obj));
/* Indexed bracketed call: FUN_00228615, FUN_00228f2e: the one-based slot (as in RIndexedCallErr); an empty slot sets
 * the error word to 0x2a73 and returns it; else before(item), fn(item, a, b), after(item), error 0 and return 0 (slots
 * 0x34 and 0x38). */
int32_t RIndexedBracketCall(int16_t slot, const int16_t *table, void (*before)(void *item),
                            void (*fn)(void *item, uint32_t a, uint32_t b), void (*after)(void *item), uint32_t a,
                            uint32_t b, int32_t *errOut);
/* Compare state: FUN_00178983, FUN_00178970: true when the state field equals 2. */
int RStateIsTwo(int state);
#endif

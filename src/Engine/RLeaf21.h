#ifndef RLEAF21_H
#define RLEAF21_H
#include <stdint.h>
#include <stddef.h>

/* Twenty-first batch: HSV colour adjusters over the colour-picker object, lazy getters, handle releases and
   retained-string setters; callees are passed in. The picker object is addressed as a byte block with the original
   field offsets. rgb2hsv is FUN_00122c82 (r, g, b, &h, &s, &v), hsv2rgb is FUN_00122adb (h, s, v, &r, &g, &b). */
typedef void (*RRgbToHsv)(uint8_t r, uint8_t g, uint8_t b, int16_t *h, int16_t *s, int16_t *v);
typedef void (*RHsvToRgb)(int h, int s, int v, uint8_t *r, uint8_t *g, uint8_t *b);

/* FUN_0001726c: converts the rgb at +0x110 to hsv at +0x25c, adds 0x14a (and 0xfed4 more when the short at +0x17c is
 * zero), writes rgb at +0x113 from h % 0x168. */
void RPickerHueShiftA(uint8_t *obj, RRgbToHsv toHsv, RHsvToRgb toRgb);
/* FUN_00017e50: as above with the fixed shift 0xb4. */
void RPickerHueShiftB(uint8_t *obj, RRgbToHsv toHsv, RHsvToRgb toRgb);
/* FUN_00017d00: hsv of the rgb at +0x1f4; the stored hue is h + 0xb4, the used hue is h - 0xb4 when that sum exceeds
 * 0x167; rgb written back to +0x1f4, inverted when the short at +0x1ca is nonzero. */
void RPickerComplement(uint8_t *obj, RRgbToHsv toHsv, RHsvToRgb toRgb);
/* FUN_000189c2: rounds the value up to a multiple of 0x40 (0x10 when the short at +0x1ca is nonzero), clamps at 0xff
 * and writes the rgb at +0x1f4. */
void RPickerQuantiseValue(uint8_t *obj, RRgbToHsv toHsv, RHsvToRgb toRgb);
/* FUN_00019e7e: fixed hue 0x1b and saturation 0x7f; raises the value by 0x10 when below 0xf0. */
void RPickerSkinTone(uint8_t *obj, RRgbToHsv toHsv, RHsvToRgb toRgb);
/* FUN_0001a308 (rgb at +0x1f4) and FUN_0001a45a (rgb at +0x110 into +0x113): folds the value to twice its distance from
 * the nearer end and clamps to 0..255. */
void RPickerFoldValue(uint8_t *obj, RRgbToHsv toHsv, RHsvToRgb toRgb);
void RPickerFoldValueB(uint8_t *obj, RRgbToHsv toHsv, RHsvToRgb toRgb);
/* FUN_0001c578: with the short at +0x1ca nonzero applies the Complement hue step, then inverts the three bytes at
 * +0x1f4 either way. */
void RPickerInvertOpposite(uint8_t *obj, RRgbToHsv toHsv, RHsvToRgb toRgb);

/* FUN_00004c38: releases and zeroes the three handle words at +0x14, +0x18 and +0x24 when set. */
void RReleaseThreeHandles(uint8_t *obj, void (*release)(uint32_t h));
/* FUN_0000b820: calls fn(cb, p, p) of the record {int32 result; fn}; a nonzero return stores -1 in the result. */
typedef struct {
    int32_t result;
    int (*fn)(void *cb, void *a, void *b);
} RTrampoline;
void RRunTrampoline(RTrampoline *t, void *cb);
/* FUN_0000e1c0: true when the handle word at +0x154 is nonzero and test(handle) is nonzero. */
int RHandleTest(const uint8_t *obj, short (*test)(uint32_t h));
/* FUN_0000e734: when cur equals first calls refill, then returns the item before cur. */
typedef struct {
    uint32_t *first;
    uint32_t *cur;
} RDequeCursor;
uint32_t RPrevItem(RDequeCursor *c, void (*refill)(RDequeCursor *c));
/* FUN_0000f5a8: replaces the owned pointer: frees the old one when different and non-null. */
void RReplaceOwned(void **slot, void *next, void (*release)(void *p));
/* FUN_0000fad4, FUN_000100e8, FUN_00011226 and the same body over other slots and constructors (FUN_000774bc,
 * FUN_0017f0c8, FUN_00083876, FUN_0003405c): lazily creates the object in the slot with create() and returns it. */
void *RLazyCreate(void **slot, void *(*create)(void));
/* FUN_0000fa7c: when the handle at +0x154 is set: tests it, runs a when the test passes, always b, clears it; then
 * returns base(obj). */
short RReleaseHandleThenBase(uint8_t *obj, short (*test)(uint32_t h), void (*a)(uint32_t h), void (*b)(uint32_t h),
                             short (*base)(uint8_t *obj));
/* FUN_0001e910: releases the retained string at +0x1c, retains the new one (if any) and passes it to title(). */
void RSetRetainedTitle(uint8_t *obj, uint32_t str, void (*rel)(uint32_t s), uint32_t (*retain)(uint32_t s),
                       void (*title)(void));
/* FUN_0001e964: only for tag 0x63667374 with a non-null data pointer: sets the title from *data and returns 0;
 * otherwise returns -50. */
int RSetTitleFromTag(uint8_t *obj, int tag, const uint32_t *data, void (*setTitle)(uint8_t *obj, uint32_t s));
#endif

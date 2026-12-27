#ifndef RLEAF16_H
#define RLEAF16_H
#include <stdint.h>
#include <stddef.h>

/* Sixteenth batch: small singletons built on other functions (passed in), mostly initialisers and guarded calls. */

/* FUN_00062cc8 and FUN_00062d10: load the SMKCarbonKit framework path with flags 0x802020: returns
   (short)load(0x802020, path, arg). The first has the full path
   "@executable_path/../Frameworks/SMKCarbonKit.framework/Versions/A/SMKCarbonKit", the second the same without its
   first two characters. */
int RLoadCarbonKit(int (*load)(uint32_t flags, const char *path, intptr_t arg), intptr_t arg, int trimmed);
/* FUN_00086fd0: runs the base call and returns 0. */
int RCallThenZero(void (*base)(void));
/* FUN_000a1f02: runs release(owner + 0x30, word@+0x268) and release(owner + 0x14c, word@+0x268), then clears the word
   at +0x26c. FUN_000a26c6: after that sets the words at +0x268 and +0x26c to owner + 0x30 and owner + 0x14c (as
   offsets). */
void RResetPair(uint8_t *owner, void (*release)(uint8_t *at, uint32_t arg));
void RInitPairOffsets(uint8_t *owner, void (*release)(uint8_t *at, uint32_t arg), uint32_t *slot268, uint32_t *slot26c);
/* FUN_000fcf1c: when the flag is zero shows the message "Please choose the Landscape orientation to print this
 * project." (kind 4, flags 0x4000); returns flag == 0. */
int RLandscapeCheck(char flag, void (*alert)(const char *msg, int kind, int flags, int a, int b, int c));
/* FUN_0013024e: after the base call stores the low half of v at +0x120 and the high half at +0x122. */
void RStoreHalves(uint8_t *obj, uint32_t v, void (*base)(void));
/* FUN_001b691c: when the free space {used = a[1] - (a[9] - a[0] >> 2)} is below n + 1 runs grow(). */
void RGrowIfNeeded(const uint32_t *a, uint32_t n, void (*grow)(void));
/* FUN_001fd350: for code 2 and zero flags runs act(obj, obj + 0x30, 2, 0). */
void RActOnCode2(uint8_t *obj, int code, int flag, void (*act)(uint8_t *obj, uint8_t *at, int a, int b));
/* FUN_00202e96 and FUN_00202ede: when the object is set runs release(object, arg); returns 0. */
int RReleaseIfSet(void *object, void *arg, void (*release)(void *object, void *arg));
/* FUN_00213924: copies a pair record: the base copy, the word at +8 and the sub-record at +0xc. */
void RCopyPairRecord(uint8_t *dst, const uint8_t *src, void (*copyBase)(uint8_t *d, const uint8_t *s),
                     void (*copySub)(uint8_t *d, const uint8_t *s));
/* FUN_00213f64: after the base init the two words at +0 and +4 point at the node itself (an empty circular list). */
void RInitCircularHead(uint32_t *words, void (*base)(void));
/* FUN_00221ac6: clears the short at +0x56 then runs two base calls. */
void RClearShortThen2(uint8_t *obj, void (*a)(void), void (*b)(void));
/* FUN_000a1700: tries lookup(obj + 0x54, key); when it finds nothing tries lookup(obj + 0x170, key). */
void RLookupEither(uint8_t *obj, int key, int (*lookup)(uint8_t *at, int key, int flag));
/* FUN_000c0362: when test(obj + 4) is nonzero runs act(obj + 4, obj + 0x20). */
void RActIfTested(uint8_t *obj, char (*test)(uint8_t *at), void (*act)(uint8_t *a, uint8_t *b));
/* FUN_001063de: runs init(obj + 8), then points the words at +8 and +0xc at it (as offsets); returns 0. */
int RInitSelfList(uint8_t *obj, void (*init)(uint8_t *at), uint32_t *w8, uint32_t *wc);
/* FUN_001eb194: clears words +0x11a and +0x11e then runs the base. */
void RClearTwoUnaligned(uint8_t *obj, void (*base)(void));
/* FUN_00268f69: stores a lookup result in a record (+0x50) and reports whether it was zero. */
int RStoreLookupResult(uint8_t *record, int result);
#endif

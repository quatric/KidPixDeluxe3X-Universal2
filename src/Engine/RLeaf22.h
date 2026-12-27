#ifndef RLEAF22_H
#define RLEAF22_H
#include <stdint.h>
#include <stddef.h>

/* Twenty-second batch: null-guarded toolbox calls, modal-close handlers and control value setters; callees are passed
 * in. Control and window words are 32-bit handles read at the original offsets. */

/* FUN_00020042, FUN_00020063 (guard on the first argument), FUN_0002007a (guard on the second): returns call() when the
 * guarded handle is non-zero, else -50 (paramErr). */
int RGuardedHandleCall(uint32_t guard, int (*call)(void));
/* FUN_00020d0c: calls fn(h, 1, 1) for each non-zero handle word at +0x4c, +0x50 and +0x54. */
void RFnOnThreeHandles(const uint8_t *obj, void (*fn)(uint32_t h, int a, int b));
/* FUN_00020f52: for the event code 'clos' stores 3 in the short at +0x38, calls quit(window word at +0x10) and returns
 * 0; other codes return base(). */
int RCloseEvent(uint8_t *obj, uint32_t code, int (*base)(void), void (*quit)(uint32_t window));
/* FUN_00023578: 'ok  ' stores 1 and 'not!' stores 2 in the short at +0x38 and quits the modal loop (returns 0); any
 * other code returns -10898. */
int RDialogResultEvent(uint8_t *obj, uint32_t code, void (*quit)(uint32_t window));
/* FUN_0002301a: result = base(); then calls notify(child, 0, -5) on the object stored in the pointer slot, when set.
 * Returns result. */
uint32_t RBaseThenNotifyChild(void *child, uint32_t (*base)(void), void (*notify)(void *child, int a, int b));
/* FUN_00020ba2: when check(get()) then runs act(get()); always returns 0. */
int RCheckedAct(void *(*get)(void), short (*check)(void *o), void (*act)(void *o));
/* FUN_000209d6: sets the control value to (short)v when it differs from the word at +0x50, with the port guard active,
 * and caches the value read back at +0x50. */
void RSetControlValueCached(uint8_t *obj, uint32_t v, void (*enter)(void), void (*leave)(void),
                            void (*set)(uint32_t ctl, int16_t v), short (*get)(uint32_t ctl));
/* FUN_00020636: reads a count with count(src, &n) starting from 1; on success adds it to the control maximum. Returns
 * the status. */
int RAddToMaximum(uint8_t *obj, void *src, short (*count)(void *src, int32_t *n), int32_t (*getMax)(uint32_t ctl),
                  void (*setMax)(uint32_t ctl, int32_t v));
/* FUN_0002068a: reads the count (default 1); on success sets it as the maximum; then sets the value to 0 and clears the
 * cached word at +0x50. */
int RResetMaximum(uint8_t *obj, void *src, short (*count)(void *src, int32_t *n),
                  void (*setMax)(uint32_t ctl, int32_t v), void (*setValue)(uint32_t ctl, int32_t v));
/* FUN_0002190e: for region code 0x23 with the nine handle words at +0x58..+0x78 set builds the rect {+0x14 + 0x1e,
   +0x16 + 0x39, +0x18 - 0x31, +0x1a - 0x37} into rgn (empty region when the rect is empty) and returns 0; otherwise
   returns base(). */
typedef struct {
    int16_t top, left, bottom, right;
} RRect16;
uint32_t RPartRegion(const uint8_t *obj, int code, uint32_t (*base)(void), void (*rectRgn)(RRect16 r),
                     void (*emptyRgn)(void));
#endif

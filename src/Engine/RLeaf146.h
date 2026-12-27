#ifndef RLEAF146_H
#define RLEAF146_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf111.h"
#include "RLeaf118.h"

/* Hundred-and-forty-sixth batch: float forwarders and getters over x87-returning callees (passed as double callbacks)
 * and two run-loop timer setups. */

typedef void (*RSetFloat146)(uint32_t p, float f, uint32_t extra);
typedef void (*RApply146)(uint32_t a, uint32_t b, uint32_t n, float f);

/* FUN_001fc2f4: set(p, (float)get(p), 0). */
void RForwardFloat(uint32_t p, RDoubleCall111 get, RSetFloat146 set);
/* FUN_0026b430: set(p, (float)get(p), extra). */
void RForwardFloatExtra(uint32_t p, uint32_t extra, RDoubleCall111 get, RSetFloat146 set);
/* FUN_001fa2ae: byte p + 0xfc clear returns the float at word (p + 0x11c) + 0x5c, else fn(p). */
double RFloatOrFn(const RGuest70 *g, uint32_t p, RDoubleCall111 fn);
/* FUN_001fb54c: byte p + 0x30 clear and vcall slot 0x88 on the virtual base (p + word (word p - 12)) true: the byte is
 * set, f = (float)get(word p + 0x20), set(word p + 0x18, f), then after(). */
void RFirstUseStart(const RGuest70 *g, uint32_t p, RVcall75 vcall, RDoubleCall111 get, RSetFloat146 set,
                    void (*after)(void));
/* FUN_0021213a: f = (float)get(a, b); for each of the word p triples (count n, size word >> 3 = m, pointer s) from p +
 * 4 with m and s non-zero: apply(s', s' + 8 * m + 8 * k, n, f) for k in [0, n) with s' = s + 8 * k. */
void RScaleRecords(const RGuest70 *g, uint32_t p, uint32_t a, uint32_t b, RDouble2_118 get, RApply146 apply);
/* FUN_0017e620: with no timer (word p + 0x24 = 0): scratch = {0, p, 0, 0, 0} context; create(0, now() + 1.4, 0, 0, 0,
 * callback, scratch); a created timer is stored and added to the current loop with the mode word at modeAddr. */
void RArmDelayTimer(const RGuest70 *g, uint32_t p, uint32_t callback, uint32_t modeAddr, uint32_t scratch,
                    double (*now)(void), RTimerCreate118 create, uint32_t (*current)(void), RCall8 add);
/* FUN_0023e980: scratch = {0, p, cbA, cbB, 0}; timer = create(allocator word at allocAddr, now(), 0.005, 0, 0,
 * callback, scratch); non-null: word p + 0x44 = timer and it is added with the mode word; returns 1 when creation
 * failed. */
int RArmFrameTimer(const RGuest70 *g, uint32_t p, uint32_t cbA, uint32_t cbB, uint32_t callback, uint32_t allocAddr,
                   uint32_t modeAddr, uint32_t scratch, double (*now)(void), RTimerCreate118 create,
                   uint32_t (*current)(void), RCall8 add);
#endif

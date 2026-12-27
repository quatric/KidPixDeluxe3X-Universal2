#ifndef RLEAF207_H
#define RLEAF207_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-seventh batch: the scaled line-to of a pen port. */

/* FUN_0022dea2: vtable slot 0x34, begin(self); pen size ushort +0x3e. The target (x = param_2, y = param_3) is mapped
 * through the port scale: y = (short +0x58 == 0) ? y + short(+0x26) - short(+0x2a) : scale(y - short(+0x2a), word
 * +0x60) + short(+0x26); x = (short +0x56 == 0) ? x + short(+0x24) - short(+0x28) : scale(x - short(+0x28), word +0x5c)
 * + short(+0x24). A pen size below 2 line-tos the mapped point. A larger pen moves to the current pen position
 * (getPen() packs v | h << 16) offset by the half pen size (doubled when the pen already sits on the target column or
 * row or one half-pen before it) and line-tos the mapped point minus that half size. Then end(self) and vtable slot
 * 0x38. Returns 0. */
uint32_t RScaledLineTo(const RGuest70 *g, uint32_t self, int16_t x, int16_t y, RVcall75 vc, RCall8 begin, RCall8 end,
                       int16_t (*scale)(int32_t v, uint32_t ratio), uint32_t (*getPen)(void),
                       void (*moveTo)(int16_t h, int16_t v), void (*lineTo)(int16_t h, int16_t v));
#endif

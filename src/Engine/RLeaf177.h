#ifndef RLEAF177_H
#define RLEAF177_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf111.h"
#include "RLeaf113.h"
#include "RLeaf118.h"

/* Hundred-and-seventy-seventh batch: styled text drawing into a clipped graphics context. */

/* FUN_0022cc20: vcall slot 0x34 starts the port; two regions are made (op 1) and the clip saved (op 2) with the user
 * region intersected (op 4) or copied (op 3) into the second; slot 0x68 (self, scratch [= the context], 0, 0) failing
 * returns its code; otherwise the port rect (op 5, shorts top, left, bottom, right at scratch + 8) gives fix =
 * fromX(top + bottom - toX(arg6)), the context is clipped to the region (op 6), the layout controls (0x7fff, 4,
 * &scratch) are set (op 7) and the text drawn (op 8 with p3, p4, p5, fix); a failure of either gives 0x2a37; slot 0x6c
 * releases the context. The clip is restored (op 9), both regions disposed (op 10) and slot 0x38 ends the port; the
 * code is returned. Ops: op(code, a, b, c, d, e, f, g). */
uint32_t RDrawStyledText(const RGuest70 *g, uint32_t self, uint32_t layout, uint32_t p3, uint32_t p4, uint32_t p5,
                         uint32_t arg6, uint32_t userRgn, uint32_t scratch, RVcall75 vcall, RCall8 op,
                         RDoubleCall111 toX, RFixed118 fromX);
#endif

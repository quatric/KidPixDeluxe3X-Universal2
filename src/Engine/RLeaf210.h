#ifndef RLEAF210_H
#define RLEAF210_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-tenth batch: a key event switch for a list window. */

/* FUN_00052d18: key = low byte of param_2. Navigation and function keys (0x08, 0x25, 0x27, 0x2e, 0x30..0x39, 0x4f,
 * 0x60..0x69) with the list object at word +0x870: vtable slot 0x38(0x426a) names the current item; when it is in 1 ..
 * short(+0x90) - 1 and the item's kind short (word +0x8c + item * 0xb8 + 0x84) is 1 or 3, prepare(list) and
 * forward(list, param_2) run. Key 0x0d sends vtable slot 0x20 with a pointer to 0x574 and key 0x1b with a pointer to
 * 0x573 (the value is stored at slot). Always returns 1. */
uint32_t RListKeyDown(const RGuest70 *g, uint32_t self, uint32_t param2, uint32_t slot, RVcall75 vc, RCall8 prepare,
                      RCall8 forward);
#endif

#ifndef RLEAF145_H
#define RLEAF145_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf111.h"

/* Hundred-and-forty-fifth batch: the float getters of the generic movie players (GenericPlayer and SAGenericPlayer;
 * _player is the word at +4 in both). The callees return x87 doubles, so they are passed in as double-returning
 * callbacks. */

typedef double (*RDoubleVcall145)(uint32_t self, uint32_t slot);

/* FUN_001fd616 (GenericPlayer) and FUN_001fd8fa (SAGenericPlayer): (float) of virtual slot 0x10 of the player (word
 * self + 4). */
float RPlayerSlotFloat(const RGuest70 *g, uint32_t self, RDoubleVcall145 vcall);
/* FUN_001fd642 / FUN_001fd926 (FUN_001fadca) and FUN_001fd69a / FUN_001fd97e (FUN_001fad9e): (float) of fn(player), the
 * player being the word at self + 4. */
float RPlayerFnFloat(const RGuest70 *g, uint32_t self, RDoubleCall111 fn);
#endif

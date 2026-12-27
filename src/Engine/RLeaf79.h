#ifndef RLEAF79_H
#define RLEAF79_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Seventy-ninth batch: deleting destructors that free one member, guarded slot calls and lazy singletons. Callees are
 * passed in; vtable slots are byte offsets handed to the RVcall75 dispatcher. */

/* FUN_0012eb68 (vptr 0x353268, member 0x43, FUN_00243fc9, base FUN_0013d226), FUN_00138258 (0x354928, 0x3e,
 * FUN_0000a6dd, FUN_00138204), FUN_001f4a98 (0x359a08, 0x18, _CFRelease, FUN_001f5b50), FUN_0023ae34 (0x35f3a8, 6,
 * _TEDispose, FUN_0021f69e), FUN_0024688a (0x3632c8, 8, _ReleaseResource, FUN_002724d4), FUN_002486f2 (0x363668, 9,
 * _LDispose, FUN_0021f69e): store the vptr, release the member word if set, call the base destructor, then
 * operator_delete. */
void RDeletingDtor(const RGuest70 *g, uint32_t obj, uint32_t vptr, uint32_t member, RCall8 release, RCall8 base,
                   RCall8 del);
/* FUN_001f58fe (field 0x58, slot 0xc, default 0), FUN_00254a84 (field 0x1c, slot 0x1c, default 7): the slot's result,
 * or the default when the field is null. */
uint32_t RGuardedSlot(const RGuest70 *g, uint32_t obj, uint32_t field, uint32_t slot, uint32_t dflt, RVcall75 vc);
/* FUN_000c0f14: short +0x34 = 1, then slot 0x18 of the object at +0x3c if set. */
void RFlagThenSlot(const RGuest70 *g, uint32_t obj, RVcall75 vc);
/* FUN_001f69c0: the byte result of slot 0x98 on the virtual-base subobject of the object at +0xc, or 0. */
uint8_t RVBaseSlot98(const RGuest70 *g, uint32_t obj, RVcall75 vc);
/* FUN_00205de2 (global 0x3848a8, size 0xb8, ctor FUN_00205cf8): allocate and construct once, return the global. */
uint32_t RLazyNewSingleton(const RGuest70 *g, uint32_t global, uint32_t size, RCall8 alloc, RCall8 ctor);
/* FUN_002141a8 (global 0x384970, maker FUN_00214168): create once, then slot 0x10 on the subobject at +0xc. */
uint32_t RLazyMadeSingleton(const RGuest70 *g, uint32_t global, RCall8 make, RVcall75 vc);
#endif

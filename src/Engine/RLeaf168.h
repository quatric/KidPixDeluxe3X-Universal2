#ifndef RLEAF168_H
#define RLEAF168_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf127.h"
#include "RLeaf151.h"

/* Hundred-and-sixty-eighth batch: a media item constructor with a kind-dependent size and a sorted chunk group save. */

/* FUN_0006f338: obj = alloc(0x24) built by ctor(obj, src, owner); by the kind word src + 8: 'VOMt', 'tBMP' or 'tMBM'
 * take the qword at src + 0x20 as the size; '3DAt', 'FWSt' or 'AWSt' take pair(slot 0x1c of src, then sizeFor(1));
 * 'TXTt' takes the qword at word (src + 0x48) + 0xfa68; anything else (0, 0). setSize(obj, scratch [= the qword], flag
 * == 0); append(owner + 0x74, scratch + 8 [= obj]) and, when the flag is set, select(owner, (short)(((word owner +
 * 0x78) - (word owner + 0x74)) >> 2) - 1). */
void RCreateMediaItem(const RGuest70 *g, uint32_t owner, uint32_t src, int16_t flag, uint32_t scratch, RCall8 alloc,
                      RCall8 ctor, RVcall75 vcall, RCall8 sizeFor, RCallPair151 pair, RCall8 setSize, RCall8 append,
                      RCall8 select);
/* FUN_001d002c (KPResourceChunksGroup saveToContainer:; _type at +4 (identifier, category), _chunks at +12): a nil
 * container reports assertFail(self); with chunk count n from count(dict): none returns 0; malloc(n * 4) failing
 * returns err(3, 0); otherwise the keys are fetched with getKeys(dict, buf, 0), sorted unsigned ascending, and
 * write(scratch [identifier, category, dict, container], key address, index) is called per key until it returns
 * nonzero; the buffer is freed and 0 is returned. */
uint32_t RSaveChunkGroup(const RGuest70 *g, uint32_t self, uint32_t container, uint32_t scratch,
                         RAssertFail127 assertFail, RCall8 count, RCall8 mallocF, RCall8 getKeys, RCall8 freeF,
                         RCall8 err, RCall8 write);
#endif

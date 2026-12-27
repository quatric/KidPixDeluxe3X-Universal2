#ifndef RLEAF181_H
#define RLEAF181_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"

/* Hundred-and-eighty-first batch: a chunk kind dispatcher, a cached string refresh and a frame item draw. */

/* FUN_000ed874: by the kind word at p2 + 8: 'scht' (0x73636874) or 0xf3636874 call slot 8 of the object at word p1 +
 * 0x74; 0x44ee / 0x44ef call slot 0x24 of the object at word p1 + 0xac when short p1 + 0xb4 == 'FS' (0x4653), otherwise
 * nothing; every other kind calls fallback(p1, p2). */
void RDispatchChunkKind(const RGuest70 *g, uint32_t p1, uint32_t p2, RVcall75 vcall, RCall8 fallback);
/* FUN_0009a5a4: o = cast(stream); an object whose word +8 is 4..0x14 always re-reads, anything else (and a failed cast)
 * returns 0 when the cached C string at cache is non-empty; the re-read takes a reference (word o + 4 + 1), read(p1,
 * scratch [= o], buf, 0) fills the string at buf, the reference is dropped (zero calls slot 4 of o), and an equal
 * string returns 0 while a different one is copied into cache and returns 1. */
uint32_t RRefreshCachedString(const RGuest70 *g, uint32_t p1, uint32_t stream, uint32_t cache, uint32_t buf,
                              uint32_t scratch, RCall8 cast, RCall8 read, RVcall75 vcall);
/* FUN_001b2997 (RFrameItem draw; _scaledFrame +28 (floats x, y, w, h), _preview +44, _cachedPreview +48, _selected byte
 * +68): with a preview, createCachedPreviewImageIfNeeded runs and a cached image is drawn into the current context's
 * graphics port (drawImage(port, x, y, w, h, image) with float bit patterns); a selected item also takes inset(scratch,
 * x, y, w, h, -4.0, -4.0) and the "frame_selection" image drawn with drawIn(image, scratch, zeroRect, 2, 1.0). */
void RDrawFrameItem(const RGuest70 *g, uint32_t self, uint32_t scratch, uint32_t zeroRect, RMsg113 msg,
                    RCall8 drawImage, RCall8 inset, RCall8 drawIn);
#endif

#ifndef RLEAF209_H
#define RLEAF209_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"

/* Two-hundred-and-ninth batch: the YouTube publish form validation and the MHK resource chunk reader. Ivar offsets come
 * from analysis/objc-KidPix3D.json. */

/* FUN_001a849b (RYouTubePublishWindowController, next-button validation): the user name label (+52) must show text, the
 * category popup (+56) must be enabled and the whitespace set be available; the title (+60) and description (+64)
 * fields must have text left after trimming that set. The tag check runs once (bit 1 of the flag word at +152 marks it
 * done and clears bit 2): a tags string (+68) longer than 1 character is split with sep and every piece must trim to a
 * length other than 1 and at most 30; the flag bit 2 = all pieces passed (it stays clear for a short tags string or no
 * pieces). The next button (+80) is enabled with -1 when bit 2 is set and 0 otherwise (and 0 on any earlier failure).
 */
void RValidatePublishForm(const RGuest70 *g, uint32_t self, uint32_t wsClass, uint32_t sep, RMsg113 msg);
/* FUN_001c8b70 (KPMHKResourceContainer chunkOfType:identifier:): returns 0 unless the resource (+4) exists, the
 * container is not for writing (byte +8 == 0) and the identifier's integerValue is non-zero. Looks the chunk up with
 * find(resource, convert(typeId), id & 0xffff, 0, outRec) (outRec: word 0 handle, +12 bytes pointer, +16 length; 0 on
 * success with a non-null bytes pointer), then releases the handle with closeHandle(handle). A chunk of category
 * 0x52674463 becomes an object by makeData(bytes, length) and a retain; any other becomes an NSData made with
 * initWithBytesNoCopy:length:freeWhenDone:0 on a fresh alloc; the result is autoreleased. */
uint32_t RChunkOfType(const RGuest70 *g, uint32_t self, uint32_t typeId, uint32_t category, uint32_t identifier,
                      uint32_t dataClass, uint32_t outRec, RMsg113 msg, RCall8 convert, RCall8 find, RCall8 closeHandle,
                      RCall8 makeData);
#endif

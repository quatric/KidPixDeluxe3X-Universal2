#ifndef RLEAF173_H
#define RLEAF173_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"
#include "RLeaf127.h"

/* Hundred-and-seventy-third batch: a directory chunk lookup and an insertion sort of 32-byte records (with its
 * copy-backward, linear-insert and iterator compare helpers). */

/* FUN_001c7579 (KPDirectoryResourceContainerReadingChunk chunkOfType:identifier:; _dataURL +4, _isComposite byte +8): a
 * non-composite chunk reports assertFail(self, 0x77); name = format(identifier, byte3, byte2, byte1, byte0 of the type
 * code, signed) ("%@/%c%c%c%c"); a null name gives 0; url = msg(dataURL, "URLByAppendingPathComponent:isDirectory:",
 * name, 0); a path that exists and is a directory (exists(path, scratch [byte]) with a non-zero byte) gives
 * autorelease(initWithURL:isDirectory:(alloc, absoluteURL(url), 0)); otherwise 0. */
uint32_t RDirectoryChunkLookup(const RGuest70 *g, uint32_t self, uint32_t typeCode, uint32_t identifier,
                               uint32_t scratch, RAssertFail127 assertFail, RMsg113 msg, RCall8 format, RCall8 exists);
/* FUN_00208960 (insertion sort over 32-byte records [first, last), less(a, b) on record addresses; scratch holds a
 * 32-byte copy), with FUN_002082a4 / FUN_002082e2 (word equal / not equal), FUN_00208322 (copy-backward of whole
 * records: dest end p3, range [p1, p2)) and FUN_00208816 (shift records up while less(value, previous)). */
void RInsertionSort32(const RGuest70 *g, uint32_t first, uint32_t last, uint32_t scratch, RCall8 less);
int RIterEqual(const RGuest70 *g, uint32_t pa, uint32_t pb);
int RIterNotEqual(const RGuest70 *g, uint32_t pa, uint32_t pb);
uint32_t RCopyBackward32(const RGuest70 *g, uint32_t first, uint32_t last, uint32_t destEnd);
void RLinearInsert32(const RGuest70 *g, uint32_t pos, uint32_t value, RCall8 less);
#endif

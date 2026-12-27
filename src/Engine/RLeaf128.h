#ifndef RLEAF128_H
#define RLEAF128_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"
#include "RLeaf127.h"

/* Hundred-and-twenty-eighth batch: a frame filter, a chunk file lookup and an XML writer start, with the message send
 * passed in as RMsg113. */

/* FUN_001b0a38 (RMovieFrameWindowController framesWithCategoryName:): the result array ([arrayClass array]) takes every
 * frame item of [[self frameItems] objectEnumerator] whose categoryName equals the name, or, when the name equals
 * otherFrames, those with no category name. */
uint32_t RFramesWithCategory(const RGuest70 *g, uint32_t self, uint32_t name, uint32_t arrayClass, uint32_t otherFrames,
                             RMsg113 msg);
/* FUN_001c7751 (KPDirectoryResourceContainer chunkOfType:identifier:): name = fmt(identifier, the four bytes of the
 * type, high first); a non-nil name: url = [word +4 URLByAppendingPathComponent:name isDirectory:0]; the file must
 * exist (the directory flag byte at scratch); then [[readingClass alloc] initWithURL:url isDirectory:flag]
 * autoreleased; else 0. */
uint32_t RChunkFileLookup(const RGuest70 *g, uint32_t self, uint32_t typeId, uint32_t identifier, uint32_t scratch,
                          uint32_t managerClass, uint32_t readingClass, RCall8 fmt, RMsg113 msg, RMsg3_127 msg3);
/* FUN_001df37f (KPXMLBufferWriter begin): [self clear]; a leftover buffer or writer (words +4, +8) trips the assertion
 * (line 0x4d); buf = create(): word +4; writer = newWriter(buf, 0): word +8; setIndent(writer, 1) and startDoc(writer)
 * not -1 add to the word +12 and return; any failure throws [writerClass exceptionFromLastError]. */
void RBeginXmlDocument(const RGuest70 *g, uint32_t self, uint32_t writerClass, RAssertFail127 assertFail, RCall8 create,
                       RCall8 newWriter, RCall8 setIndent, RCall8 startDoc, RCall8 thrower, RMsg113 msg);
#endif

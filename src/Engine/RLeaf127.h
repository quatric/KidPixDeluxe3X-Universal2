#ifndef RLEAF127_H
#define RLEAF127_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"
#include "RLeaf116.h"

/* Hundred-and-twenty-seventh batch: archive and registry parser Objective-C methods with the message send passed in as
 * RMsg113 (RMsg3_127 for three arguments); assertFail(self, line) stands for the assertion handler call. Ivar offsets
 * come from analysis/objc-KidPix3D.json. */

typedef uint32_t (*RMsg3_127)(uint32_t recv, const char *sel, uint32_t a, uint32_t b, uint32_t c);
typedef void (*RAssertFail127)(uint32_t self, uint32_t line);

/* FUN_001c4a57 (KPArchiveCompositeChunk chunkOfType:identifier:): a nil identifier trips the assertion (line 0xf0); key
 * = [[keyClass alloc] initWithType:identifier:] autoreleased; a key looks up word +4's objectForKey, else 0. */
uint32_t RLookupChunk(const RGuest70 *g, uint32_t self, uint32_t typeId, uint32_t identifier, uint32_t keyClass,
                      RAssertFail127 assertFail, RMsg113 msg);
/* FUN_001c698f (KPDirectoryResourceContainerReadingChunk enumerateChunks:): a clear byte +8 (isComposite) trips the
 * assertion (line 0x88); with a callback: [[self class] enumerateChunksAtURL:word +4 processor:cb]; else 0. */
uint32_t REnumerateReadingChunk(const RGuest70 *g, uint32_t self, uint32_t enumerate, RAssertFail127 assertFail,
                                RMsg113 msg);
/* FUN_001c6bd4 (KPDirectoryResourceContainer initWithReadingURL:): obj = superInit(self); a url the class validates is
 * copied to word +4 with bit 0 of word +8 set and obj returned; otherwise the object is released and 0 returned. */
uint32_t RInitDirectoryReading(const RGuest70 *g, uint32_t self, uint32_t url, RCall8 superInit, RCall8 release,
                               RMsg113 msg);
/* FUN_001c6adc (initWithWritingURL:): as above for writing: the url's path must exist or makeDir(manager, url) succeed
 * (bit 1 of word +8). */
uint32_t RInitDirectoryWriting(const RGuest70 *g, uint32_t self, uint32_t url, uint32_t managerClass, RCall8 superInit,
                               RCall8 release, RCall8 makeDir, RMsg113 msg);
/* FUN_001dda41 (KPRegistrySubParserDelegate init...): a nil end element name trips the assertion (line 0x2b); obj =
 * [self init]; missing root, name or resource releases obj and returns 0; otherwise word +4 = [resource retain], +8 =
 * builder, +12 = [[array alloc] initWithObjects:name], +0x14 = [name copy], +0x18 = root; returns obj. */
uint32_t RInitSubParser(const RGuest70 *g, uint32_t self, uint32_t root, uint32_t name, uint32_t resource,
                        uint32_t builder, uint32_t arrayClass, RAssertFail127 assertFail, RCall8 release, RMsg113 msg);
/* FUN_001cb07a (KPRegistryParserDelegate parser:didEndElement:): the sub parser delegate must be the serializer
 * (assertion line 0x18b); the name is removed from the stack; equal to name1 it ensures a dictionary for the top
 * element in the restoring dictionary; else equal to name2 runs the builder's word at (word builder) + 40 on the
 * builder (word +4); then xmlParser setDelegate:self and setSubParserDelegate: (argument not shown by the decompiler:
 * nil assumed). */
void RSubParserEnded(const RGuest70 *g, uint32_t self, uint32_t serializer, uint32_t xmlParser, uint32_t name,
                     uint32_t name1, uint32_t name2, uint32_t dictClass, RAssertFail127 assertFail,
                     RIndirect116 builderFn, RMsg113 msg, RMsg3_127 msg3);
#endif

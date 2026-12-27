#ifndef RLEAF171_H
#define RLEAF171_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf113.h"

/* Hundred-and-seventy-first batch: a file read wrapper and a resource container chunk append. */

/* FUN_00224800: vcall slot 0x18 of self (is open) false reports code 0x286f; a null buffer 0x286e; otherwise n =
 * read(word self + 4, buf, word count): a failed read of a zero count asks emptyRegular(fd): 1 = regular empty file (a
 * successful 0), 0 = fstat worked but no match (failure), anything else = fstat failed (retried while errnoF() == 4); a
 * failure sets word count to 0xffffffff and reports lastError(); success stores n. The code goes to report(code) (0 on
 * success). */
void RFileReadBytes(const RGuest70 *g, uint32_t self, uint32_t buf, uint32_t countAddr, RVcall75 vcall, RCall8 readF,
                    RCall8 emptyRegular, RCall8 errnoF, RCall8 lastError, RCall8 report);
/* FUN_001c84ba (KPMHKResourceContainer appendChunk:type:identifier:; _resource at +4, _isForWriting byte at +8): a
 * composite chunk or a zero integerValue of the identifier returns err(0, 0); a container not opened for writing closes
 * its resource with closeRes and clears it; a missing resource is created with newRes() (on failure err(0, 0)) and
 * flagged for writing; chunkObj = makeChunk(chunk, category) with, when non-null, data / length / bytes sent through
 * msg and write(resource, idConv(identifier), integerValue & 0xffff, 0, bytes, length, writeCb, chunkObj) returning 0
 * on success (returns 0 at once); afterwards err(3, 0) is returned after releasing chunkObj. */
uint32_t RAppendResourceChunk(const RGuest70 *g, uint32_t self, uint32_t chunk, uint32_t category, uint32_t identifier,
                              uint32_t writeCb, RMsg113 msg, RCall8 closeRes, RCall8 newRes, RCall8 makeChunk,
                              RCall8 idConv, RCall8 write, RCall8 err);
#endif

#ifndef RLEAF220_H
#define RLEAF220_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Two-hundred-and-twentieth batch: the best square printer resolution search and the named entry append of the archive
 * directory. */

typedef struct {
    RCall8 getCurrentPrinter; /* PMSessionGetCurrentPrinter(session, printerAddr); 0 on success */
    RCall8 resolutionCount;   /* PMPrinterGetPrinterResolutionCount(printer, countAddr) */
    RCall8 indexedResolution; /* PMPrinterGetIndexedPrinterResolution(printer, index, resAddr); 0 on success */
    RCall8 setResolution;     /* PMSetResolution(settings, resAddr) */
} RPrintResolutionOps;
/* FUN_002348ab: scratch is 0x28 guest bytes: count word at +0, printer word at +4, the candidate PMResolution (two
 * doubles) at +8 and the best one at +0x18, zeroed here. When the current printer reports more than one resolution,
 * indices 1..count are scanned and the largest one whose horizontal and vertical values are equal is kept; if none was
 * kept (best still 0) PMSetResolution(settings, best) is called with 0 x 0, as the original does. */
void RChoosePrintResolution(const RGuest70 *g, uint32_t settings, uint32_t scratch, const RPrintResolutionOps *ops);

typedef struct {
    RCall8 makeName;     /* FUN_001d2409(nameOut, dir + 0x14, name): the entry's path string */
    RCall8 buildEntry;   /* FUN_001d1cb0(entryOut, nameAddr, a, b, size, c, d) */
    RCall8 pushEntry;    /* FUN_001d21da(dir, entry) */
    RCall8 destroyEntry; /* FUN_001d1fc8(entry) */
    RCall8 disposeName;  /* the string's rep dispose */
    RCall8 entrySize;    /* FUN_001d2f6c(lastEntryAddr, 0): bytes the new directory record adds */
} RDirAppendOps;
/* FUN_001d24b4: the directory dir is a vector of 12 byte entries (begin word +0, end word +4), with the running data
 * size at +0xc, the record size at +0x10 and the name string at +0x14. A name without '/', a non-zero data pointer and
 * size, an entry count below *maxEntries and size + dir[3] within *maxBytes append one entry (built from the name, a,
 * b, size, c, d with entryScratch and nameScratch as guest scratch), then dir[3] grows by size and dir[4] by
 * entrySize(end - 0xc). `name` is a guest C string pointer. */
void RDirAppendEntry(const RGuest70 *g, uint32_t dir, uint32_t name, uint32_t a, uint32_t dataPtr, uint32_t size,
                     uint32_t c, uint32_t d, uint32_t maxEntries, uint32_t maxBytes, uint32_t entryScratch,
                     uint32_t nameScratch, const RDirAppendOps *ops);
#endif

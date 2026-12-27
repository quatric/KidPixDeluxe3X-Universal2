#ifndef RMHWKINDEX_H
#define RMHWKINDEX_H
#include <stdint.h>

/* What FUN_001d5454 extracts from an MHWK/RSRC archive header before building its 0x40 byte
   resource object (all offsets from the start of the archive). */
typedef struct RMhwkIndex {
    uint32_t dirOffset; /* BE32 at +0x14 */
    uint32_t dirSize;   /* BE16 at +0x18 */
    uint32_t typeCount; /* BE16 at dir+2 */
    uint32_t typeTable; /* BE16 at dir: offset of the type entries inside the directory */
    uint32_t fileTable; /* dirOffset + dirSize + 4 */
    uint32_t fileCount; /* BE16 at dirOffset + dirSize + 2 */
} RMhwkIndex;

/* Returns 1 and fills `out` when the header is consistent: 'MHWK' with a length of size - 8 (at
   least 20), 'RSRC' version 0x100, the stored total equal to `size`, a directory of at least 4
   bytes lying inside the archive together with the file table, at least 4 bytes after the
   directory and a file table big enough for fileCount 10 byte entries. Otherwise 0. */
int RMhwkParse(const uint8_t *buf, uint32_t size, RMhwkIndex *out);
#endif

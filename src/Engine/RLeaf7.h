#ifndef RLEAF7_H
#define RLEAF7_H
#include <stdint.h>
#include <stddef.h>

/* Seventh batch of small engine functions (see RLeaf6.h). */

/* FUN_000b72d2: calls fn(item) for every pointer in [begin, end). */
void RForEachPtr(void *const *begin, void *const *end, void (*fn)(void *));
/* FUN_000b8bb2: the short at +0x7c of an object's pointee, 0 for a null object. */
int16_t RSubShort7c(const int16_t *obj_pointee_or_null);
/* FUN_000ce1d8: clears four words. */
void RZero4(uint32_t w[4]);
/* FUN_000fde7a: clears seven words, sets word 7 = 1 and word 8 = 4. */
void RInitCounter9(uint32_t w[9]);
/* FUN_001011b0: a direction record: dir 1 or -1 picks (from, to) out of a two-word table (table[0], table[0x10])
 * swapped, and a flag word (0 or 0x10). */
typedef struct RDirRec {
    int16_t dir;
    uint32_t a, b;
    int16_t flag;
} RDirRec;
void RSetDirection(RDirRec *r, int16_t dir, uint32_t first, uint32_t last);
/* FUN_00124e1e: pen size from a setting: 3 when 0 or above 127. Always returns 1. */
int RPenFromSetting(int16_t setting, int16_t *penSize);
/* FUN_00149688: finds a node with the given id in a list that begins at +0x14 and links through +0xc (the scan result
 * is unused by the original). */
typedef struct RIdNode {
    struct RIdNode *next;
    int16_t id;
} RIdNode;
RIdNode *RFindIdInChain(RIdNode *head, int16_t id);
/* FUN_0010796e: finds the row of a grid for a point (the running height starts at rowHeights[0]); returns the row index
 * or -1. */
int RGridRowFor(int16_t x, int16_t y, const int16_t bounds[4], const int16_t *rowHeights, const int16_t *rowIds,
                int16_t extra);
#endif

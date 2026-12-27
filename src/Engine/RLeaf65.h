#ifndef RLEAF65_H
#define RLEAF65_H
#include <stdint.h>
#include <stddef.h>
#include "RLeaf55.h"

/* Sixty-fifth batch: hand-ported palette expansion, insertion shift, word fill, point scaling and list walks; callees
 * are passed in and host structs stand in for guest chains. */

/* FUN_0022aa31 (skipZero 0), FUN_0022ab16 (skipZero 1): expands h rows of w 8-bit indices through the 32-bit palette;
 * dstStride and srcStride are byte steps per row, and with skipZero index 0 leaves the destination untouched. */
void RPaletteExpand(uint8_t *dst, const uint8_t *src, int16_t dstStride, int16_t srcStride, int16_t w, int16_t h,
                    const uint32_t *pal, int skipZero);
/* FUN_00208816: unguarded insertion of the 8-word item at pos: while less(item, pos - 8 words) holds the preceding
 * entry shifts up; the item is stored at the final slot. */
void RInsertItem8(uint32_t *pos, const uint32_t item[8], char (*less)(const uint32_t *a, const uint32_t *b));
/* FUN_002753c4: after prepare(v, n) n words of *val fill the vector from begin and end becomes begin + n * 4. */
void RFillWords65(RVec55 *v, int n, const uint32_t *val, void (*prepare)(RVec55 *v, int n));
/* FUN_0026d2c2: maps the point (shorts v, h in in[0], in[1]) through the rect at +0x24..+0x2a (left, top at +0x24,
 * +0x26; origin at +0x28, +0x2a): with the short at +0x56 (horizontal) or +0x58 (vertical) non-zero the offset from the
 * origin goes through scale(off, word at +0x5c or +0x60) first; out[1] is the horizontal and out[0] the vertical
 * result. */
void RMapPointScaled65(const uint8_t *obj, int16_t *out, const int16_t *in, int16_t (*scale)(int off, uint32_t k));
/* FUN_00213e90: runs f(node payload at +8) for each node of the circular list from first up to (not including) last;
 * returns f. */
typedef struct RLNode65 {
    struct RLNode65 *next;
    struct RLNode65 *prev;
    uint32_t payload;
} RLNode65;
void (*RForEachNode(RLNode65 *first, RLNode65 *last, void (*f)(uint32_t payload)))(uint32_t);
/* FUN_0026298e: frees every node of the singly linked chain held at +0x1c of the host struct. */
typedef struct RSNode65 {
    struct RSNode65 *next;
} RSNode65;
typedef struct {
    uint8_t pad[0x1c];
    RSNode65 *head;
} RChain65;
void RFreeChain(RChain65 *c);
/* FUN_002747aa: destroy(rec) for each 0x18 byte record of the vector, then fin(v). */
void RDestroyRecords24(RVec55 *v, void (*destroy)(uint8_t *rec), void (*fin)(RVec55 *v));
#endif

#ifndef RLEAF61_H
#define RLEAF61_H
#include <stdint.h>
#include <stddef.h>

/* Sixty-first batch: hand-ported grid and vector helpers, key messages and bounded calls; callees are passed in and
 * guest fields use memcpy at the original offsets. */

/* FUN_0008f2cc: inserting a 16-bit item at pos in the vector {begin, end, cap}: when the vector is full or pos is not
 * the end grow(v, pos, item) runs, else the item is stored at end and end advances by 2; returns begin + ((pos - begin)
 * & ~1). */
typedef struct {
    uint8_t *begin;
    uint8_t *end;
    uint8_t *cap;
} RVec61;
uint8_t *RInsertShortAt(RVec61 *v, uint8_t *pos, const uint16_t *item,
                        void (*grow)(RVec61 *v, uint8_t *pos, const uint16_t *item));
/* FUN_000884a8: for w * h cells replaces the value with v (all cells, or only those equal to match when onlyMatch is
 * set). */
void RGridReplace(int32_t *cells, uint16_t w, uint16_t h, int32_t v, int32_t match, int onlyMatch);
/* FUN_00073418: with the word at +0x14c zero tests the point (shorts v, h) against the rect shorts at +0x150 (left),
 * +0x152 (top), +0x154 (right), +0x156 (bottom) with right and bottom exclusive; otherwise returns call(handle, pt). */
uint32_t RPointInRectOrHandle(const uint8_t *obj, const int16_t *pt, uint32_t (*call)(uint32_t h, const int16_t *pt));
/* FUN_00089de4: key 0x0d posts 0x4a40, key 0x1b posts 0x4a3f through post(msg); other keys post nothing; returns 1. */
int RKeyToPost(int key, void (*post)(uint32_t msg));
/* FUN_0007ed26, FUN_0008d80c: call() for an index inside [0, count), else 0. */
uint32_t RBoundedCall(int idx, int count, uint32_t (*call)(void));
#endif

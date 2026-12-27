#ifndef RLEAF5_H
#define RLEAF5_H
#include <stdint.h>
#include <stddef.h>
#include "RLeaf4.h"

/* Fifth batch of small engine functions (see RLeaf.h to RLeaf4.h). */

/* FUN_00088126: scanline flood fill on a grid of 32 bit cells (w x h, row major): when cell (x, y) holds `target` the
   run around it is set to `fill` and the rows above and below are filled from the run's cells (recursively, as the
   original does). Does nothing when fill == target (the original would never stop). */
void RScanFill(uint32_t *cells, uint16_t w, uint16_t h, int16_t x, int16_t y, uint32_t target, uint32_t fill);

/* FUN_0008c2f6: selects an item (-1 .. count-1) of a menu: the old item is unchecked, the new one checked through
   `check(ctx, itemNo, on)` (items are 1 based). Returns 0 on success, 1 when out of range. */
int RMenuSelect(int *sel, int16_t i, size_t count, void (*check)(void *ctx, int item, int on), void *ctx);
/* FUN_0008c94c: a press inside `area` picks the item `pick(pt)` gives, outside the current one `keep(cur)` gives; the
 * result is stored in *out. Returns 1. */
int RPickInArea(const RRect16 *area, const int16_t pt[2], int16_t cur, int16_t (*pick)(void *ctx, const int16_t pt[2]),
                int16_t (*keep)(void *ctx, int16_t cur), void *ctx, int *out);
/* FUN_0008ce64: zeroes an array of shorts and sets *marker to -1. */
void RClearShorts(int16_t *a, size_t n, int16_t *marker);
/* FUN_0008fa8c: the Escape key (0x1b) posts code 0xd80 (with `arg`); any other key goes to `forward`. Returns 1. */
int RKeyOrEscape(char key, void (*post)(void *ctx, uint32_t code, int16_t arg), int16_t arg,
                 void (*forward)(void *ctx, char key), void *ctx);
/* FUN_0009377a: the first non-zero result of `f` over the items, 0 when none. */
int RFirstNonZero(void *const *items, size_t n, int (*f)(void *ctx, void *item), void *ctx);
/* FUN_0009882a: drops one reference of each item (a count at +4) and destroys those that reach 0; then empties the
 * list. */
typedef struct RRefItem {
    uint32_t pad;
    int32_t refs;
} RRefItem;
size_t RReleaseAll(RRefItem **items, size_t n, void (*destroy)(RRefItem *item));
/* FUN_000a1e2a: true when both objects have an inner record and the first's short key is smaller. */
int RLessByKey(const int16_t *keyA, const int16_t *keyB);
/* FUN_000b102e: gives the defaults 10 (int) and 1000 (short) when a target exists; returns 1, else 0. */
int RCaptureDefaults(int present, int32_t *a, int16_t *b);
/* FUN_000c393c: true when `flag` is set, else the inner short (+0x46) when an inner record exists. */
int RIsActive(int16_t flag, const int16_t *inner);
/* FUN_000fbe86: true when all `count` bytes are zero, else the byte at 1-based position `sel`. */
uint8_t RAllZeroOrSelected(const uint8_t *bytes, int count, uint16_t sel);
/* FUN_000fdec6: a value 1..3 is stored in *a, a value 4..7 in *b. */
void RStoreRanges(int32_t *a, int32_t *b, int32_t v);
/* FUN_001241a8, FUN_0012440a, FUN_0012466c: a pen size from the tool's size field: v when 1..0x7f, else `def` (5, 1 and
 * 1). */
int16_t RPenSize(int16_t v, int16_t def);

/* Circular doubly linked lists with a sentinel (FUN_00103532, FUN_001035dc, FUN_0010361a, FUN_00106968): nodes hold
 * three words of payload. */
typedef struct RDNode {
    struct RDNode *next, *prev;
    uint32_t w0, w1, w2;
} RDNode;
/* FUN_00103532: w1 of the n-th (1 based) node, 0 when n is past the end. */
uint32_t RDListNthW1(const RDNode *head, int n);
/* FUN_001035dc: the first node whose w1 is `key`, or NULL. */
RDNode *RDListFindW1(RDNode *head, uint32_t key);
/* FUN_0010361a, FUN_00106968: the n-th (1 based) node, or NULL. */
RDNode *RDListNth(RDNode *head, int n);
/* FUN_00106348: copies the first w0 (as shorts) of up to `max` nodes into out (adding bias[1], the short at +2 of a
   four byte record, when `useBias` and bias given); *count gets the number copied, or the length of the list when out
   is NULL. */
void RDListCopyShorts(const RDNode *head, int16_t *out, int16_t max, int16_t *count, int useBias, const int16_t *bias);

/* FUN_000c373c (and its shorter twin FUN_000c0a1c without the last three fields): copies a slide record and counts it
 * one more use. */
typedef struct RSlideRec {
    uint32_t a, b;
    int16_t c, d, e, f, g, h;
    uint32_t i, j;
    int16_t k;
} RSlideRec;
void RSlideRecCopy(RSlideRec *dst, const RSlideRec *src, int full);

/* FUN_0000b9f0, FUN_0000ba10, FUN_0000ba34: the float tuple record (see RParseFloatTuple): constructor from four
 * values, copy, and defaults {0, 1, 1, 1}. */
void RFloatTupleSet(RFloatTuple *t, float a, float b, uint16_t n, float c);
void RFloatTupleCopy(RFloatTuple *dst, const RFloatTuple *src);
void RFloatTupleDefault(RFloatTuple *t);
/* FUN_0000a696: copies an RGBA colour (bytes r, g, b, a) and clears the top bit of its fourth byte unless that byte is
 * 0xff. */
void RColorCopyMasked(uint8_t dst[4], const uint8_t src[4]);
/* FUN_0000a6b4: a record of four shorts (the third pair's second left 0) and a long. */
typedef struct RShortQuad {
    uint32_t tag;
    int16_t a, b, c, d;
} RShortQuad;
void RShortQuadSet(RShortQuad *q, int16_t a, int16_t b, int16_t c, uint32_t tag);
/* FUN_00009f34: links `node` (next, value, priority) into the singly linked list at *head in order of priority: before
 * the first node whose priority is not smaller. */
typedef struct RPrioNode {
    struct RPrioNode *next;
    void *value;
    int priority;
} RPrioNode;
void RPrioInsert(RPrioNode **head, RPrioNode *node, void *value, int priority);
/* FUN_00005e5c: appends a 4 byte element to a vector {begin, end, cap}; when full `grow` runs (returns the new end). */
typedef struct RVec4 {
    uint32_t *begin, *end, *cap;
} RVec4;
void RVec4Push(RVec4 *v, const uint32_t *value, void (*grow)(RVec4 *v, const uint32_t *value));
/* FUN_0000a72a: the string of a record, or the default "" when it has none. */
const char *RStringOrEmpty(const char *s);
/* FUN_0000db36: stores a short in a global and returns the old value. */
int16_t RExchangeShort(int16_t *slot, int16_t v);

/* FUN_00009f6c (0x20 bytes) and FUN_0000a5c3 (300 bytes): returns the block in *slot, allocating it zeroed on first
 * use. */
void *RLazyZeroed(void **slot, size_t size);
/* FUN_00010170: initialises a settings record: shorts at +0, +2 .. +0xe get 1, 0, 1, 1, 1, 1, 0, 0, the long at +0x10
   is 0, the name at +0x14 is `name`, the two 0x100 byte tables at +0x214 and +0x314 are cleared and the shorts at
   +0x414 and +0x416 are 0 (the record is 0x418 bytes). */
void RInitSettingsRecord(uint8_t *rec, const char *name);
/* FUN_00062482, FUN_0006b320, FUN_0006b374: a window rect from the screen rect: shrinks `screen` by the margin of `win`
   (top += top + 10 - bottom, bottom -= the same; left and right alike). RInsetWindow10 (FUN_0006b320) then insets
   another 10 on every side; RInsetWindowFlip (FUN_0006b374) only on right/bottom, and the left one is moved by `flip` ?
   (win.right + left - 10 - win.left) : +10. */
void RInsetWindow(RRect16 *out, const RRect16 *screen, const RRect16 *win);
void RInsetWindow10(RRect16 *out, const RRect16 *screen, const RRect16 *win);
void RInsetWindowFlip(RRect16 *out, const RRect16 *screen, const RRect16 *win, int16_t flip);
/* FUN_00085fc2: a tool kind of 3..6 is kept, anything else becomes 7. */
int32_t RClampToolKind(int32_t kind);
/* FUN_0008ce34: sets the flag at index i (0 <= i < n) to 1. FUN_0008d7de counts the non-zero flags among the first n.
 */
void RSetFlagAt(int16_t *flags, size_t n, int16_t i);
int16_t RCountNonZero(const int16_t *flags, int16_t n);
/* FUN_000928c4: skips `count` NUL terminated strings from p and returns the position after the last one. */
const char *RSkipStrings(const char *p, int16_t count);
/* FUN_000936ea, FUN_00093702, FUN_0009371a: the alpha (+3), blue (+2) and green (+1) byte of a colour record, 0 when it
 * is absent. */
uint8_t RColorByte(const uint8_t *color, int index);
/* FUN_0008ced6: RSpanLimit with a signed maximum. */
int RSpanLimitSigned(int16_t a, int16_t b, int16_t max);
#endif

#ifndef RLEAF3_H
#define RLEAF3_H
#include <stdint.h>
#include <stddef.h>

/* Third batch of small call-free engine functions (see RLeaf.h, RLeaf2.h). */

/* FUN_0000a648: drops one reference of a {short count; void *data} block held through *slot; at 0 frees data and the
 * block and clears *slot. */
typedef struct RShortRef {
    int16_t count;
    void *data;
} RShortRef;
void RShortRefRelease(RShortRef **slot);

/* FUN_0000bb4a: parses "%f,%f,%u,%f," into {float a; float b; uint16 n; float c}; the record is only written when all
 * four values parse. Always returns 0. */
typedef struct RFloatTuple {
    float a, b;
    uint16_t n;
    float c;
} RFloatTuple;
int RParseFloatTuple(RFloatTuple *out, const char *text);

/* The velocity limiters of three tool classes (FUN_000181ce, FUN_0001a858, FUN_0001c2e4). vx,vy are the velocity
   (+0x1fc, +0x200), max the limit (+0x204); speed (+0x1f8) and angle (+0x1f4) are recomputed. They do nothing when the
   velocity is 0. */
typedef struct RVelocity {
    float angle, speed, vx, vy, max;
} RVelocity;
/* FUN_000181ce: speed' = sqrt(speed * max); the vector is rescaled to speed' only when speed' < max. */
void RVelocityLimitSqrt(RVelocity *v);
/* FUN_0001a858: when speed < max, speed' = speed^2 / max and the vector is rescaled to it. */
void RVelocityLimitSquare(RVelocity *v);
/* FUN_0001c2e4: turns the angle by (sqrt(speed*max)/speed) * pi / (6 / n) towards counter-clockwise (ccw == 0) or
 * clockwise, keeps the speed. */
void RVelocityTurn(RVelocity *v, int16_t n, int16_t cw);

/* FUN_0001e1fe: sets a state byte (+0x1b) from a command: 0 clears it, -1 or -2 flips it, anything else leaves it. When
   it changed `changed` is called. Returns 0x81 when the byte is set after the call, 0 when it is clear. */
uint8_t RToggleFlag(uint8_t *flag, int16_t command, void (*changed)(void *ctx), void *ctx);

/* FUN_0002aaa8: the median of three values for std::__median, `less` compares the dereferenced values; returns the
 * pointer holding the median. */
typedef int (*RLessValue)(uint32_t a, uint32_t b);
uint32_t *RMedianOf3(uint32_t *a, uint32_t *b, uint32_t *c, RLessValue less);

/* FUN_00026f58, FUN_00026fe4, FUN_00027070: send an otherwise zeroed event record with code 0xf3, 0xf2 and 0xf1 (the
   code is the second and the last field, the short after the first is -1) through the object's send slot (vtable +8,
   second argument 0). */
typedef struct RCodeEvent {
    uint32_t zero0;
    int16_t minus1;
    uint32_t code;
    uint8_t b[3];
    uint16_t s0, s1;
    uint32_t w[3];
    uint16_t s2, s3;
    uint32_t codeEnd;
} RCodeEvent;
void RSendCodeEvent(uint32_t code, void (*send)(void *ctx, const RCodeEvent *ev), void *ctx);

/* Also these ten identical event senders (they differ only in the code): FUN_0004e560 0xf2, FUN_0004e5f0 0xf1,
   FUN_0004f6ac 0xf0, FUN_0004f73c 0xf3, FUN_0004f7cc 0xf2, FUN_0004f85c 0xf1, FUN_00052c8c 0xf3, FUN_0005315e 0xf2,
   FUN_000531ee 0xf1, FUN_0005327e 0xf0: all are RSendCodeEvent(code, ...). */

/* QuickDraw style rect and point (v first). */
typedef struct RRect16 {
    int16_t top, left, bottom, right;
} RRect16;
int RPointInRect16(const RRect16 *r, const int16_t pt[2]);

/* FUN_00066164: hit test of a two button control. Nothing when not enabled. A press in `first` returns 4; a press in
   `second` selects (1, mode == 0 ? 3 : 2), refreshes and returns 5; otherwise 0. */
typedef struct RTwoButtons {
    int16_t enabled, mode;
    const RRect16 *first, *second;
} RTwoButtons;
int16_t RTwoButtonsHit(const RTwoButtons *c, const int16_t pt[2], void (*select)(void *ctx, int16_t a, int16_t b),
                       void (*refresh)(void *ctx), void *ctx);

/* FUN_0007347e: hit test of a box control; returns 0 when idx is -1. `open` is (flagA == 0 || flagB != 0). When open,
   an owner that is present must have ownerShow != 0; when not open the owner must be present with ownerShow != 0 and
   ownerKind == 2. With an all zero box the answer comes from `fallback`, else the point must be inside `box`. */
typedef struct RBoxCtl {
    int16_t idx, flagA, flagB;
    int has;
    int16_t ownerShow, ownerKind;
    RRect16 box;
} RBoxCtl;
uint16_t RBoxCtlHit(const RBoxCtl *c, const int16_t pt[2], uint16_t (*fallback)(void *ctx, const int16_t pt[2]),
                    void *ctx);

/* FUN_00053ed6, FUN_00053fda, FUN_000540b2 (slots 0x20, 0x28, 0x24 of each child's +0x1b0 object): runs `visit` over
   the child objects of `primary` when the mode word is 0, else over `alt` (when present). Records without such an
   object are skipped. All return 1. */
typedef struct RChildList {
    void *const *items;
    int16_t count;
} RChildList;
int RBroadcast(int mode, const RChildList *primary, const RChildList *alt, void (*visit)(void *ctx, void *child),
               void *ctx);

/* FUN_0008ec91 and FUN_000a481c are copies of FUN_0002aaa8: RMedianOf3. */

/* FUN_000931be: trims the spaces at both ends of a string in place. Returns 1 when it holds anything but spaces, else 0
 * (and leaves the string alone). */
int16_t RTrimSpaces(char *s);

/* FUN_00093512: steps a cursor over rows of cells. cur == NULL: starts at `first` when there is one (returns 1).
   Otherwise moves one cell (4 bytes) on; at the end of a row (cell index below 0) the row count `rows` drops and the
   next row starts `rowBytes` further on; when no row is left the cursor and `first` are cleared and 0 is returned.
   `cellsPerRow` is right - left of the cell rect. */
typedef struct RCellIter {
    uint8_t *cur, *first;
    int32_t cellsLeft, rowsLeft;
    int32_t rowBytes;
    int16_t left, right;
} RCellIter;
int RCellIterNext(RCellIter *it, int cellsPerRow);

/* FUN_0008c374: the column under a point: (h - left) / width (C division) must be in 0..count-1 (count = bytes / 16 of
   the list); then `select` runs with it. Returns the column or -1. */
int RColumnFromPoint(int16_t h, int16_t left, int16_t width, uint32_t count, void (*select)(void *ctx, int col),
                     void *ctx);

/* FUN_0008cd54: recenters `obj` (top, left, bottom, right) on `target`'s vertical middle and on column `col` of a strip
   that starts at self.left and has columns of `width`, then copies it to `dst` (with dst.right = dst.left + width). */
void RRecenterColumn(RRect16 *obj, RRect16 *dst, const RRect16 *target, int16_t selfLeft, int16_t width, int16_t col);

/* FUN_000a55f4: from an audio format record, returns whether it has more than 1 channel; `*rate` (when given) gets
   0x3e80000 / frames (0 when frames is 0) and
   `*channels` the channel count. */
int RAudioFormatInfo(int32_t frames, uint16_t channels, uint32_t *rate, uint16_t *channelsOut);

/* FUN_00070922, FUN_000a557a, FUN_000a5ee0: return a rect of the object's bounds, or all zeros when it is absent
   (FUN_000a557a and FUN_000a5ee0 also when its +4 short is 0). RRectOrZero is that. */
RRect16 RRectOrZero(const RRect16 *r, int present);

/* Page object lists (a vector of object pointers plus an optional primary movie object). Objects carry a four character
 * type (+8) and a short id (+0xc). */
#define RTAG(a, b, c, d) (((uint32_t)(a) << 24) | ((uint32_t)(b) << 16) | ((uint32_t)(c) << 8) | (uint32_t)(d))
#define RTAG_MOV         RTAG('t', 'M', 'O', 'V')
#define RTAG_ANY         0x3f3f504fu /* '??OP': matches every type */
typedef struct RTypedObj {
    uint32_t type;
    uint16_t id;
} RTypedObj;
typedef struct RObjList {
    RTypedObj *const *items;
    size_t count;
    const RTypedObj *primary;
} RObjList;

/* FUN_000b6de4: the next free id for a type: the largest id among objects of `type` (and of the primary object when
 * type is 'tMOV'), plus 1. */
int16_t RNextObjectId(const RObjList *l, uint32_t type);
/* FUN_000b6e6c: true (and `play` runs with the object) for the media types 'tMOV', 'tBMP', 'tMBM', 't3DA', 'tTXT',
 * 'tWAV' and 'tSWF'. */
int RPlayIfMedia(RTypedObj *o, void (*play)(void *ctx, RTypedObj *o), void *ctx);
/* FUN_000b6fb6: steps the 1-based cursor *pos to the next object of `type` ('??OP' takes any, a NULL slot also stops);
 * *out gets it, or NULL and 0 at the end. */
int RNextObjectOfType(const RObjList *l, int16_t *pos, RTypedObj **out, uint32_t type);

/* FUN_000cb8ba: turns a C string in place into a Pascal string (length byte first, at most 254 characters; the buffer
 * must have room for the extra byte). */
char *RCToPascal(char *s);
/* FUN_000d0f6e: the fixed point (16.16) step for a position in a two part strip: 0x10000 outside both parts; the upper
   part (pos > base + 0x23) gives (pos - base - 0x23) * 0x800 + 0x10000 for 0..0x23, the lower part (base <= pos < base
   + 0x23, but not pos == base + 0x23) (pos - base) * 0x500 + 0x5000. */
int32_t RStripStep(int16_t base, int16_t pos);

/* FUN_000c6cfa: cuts a trailing ".kpp" (any case) off a name that is longer than 4 characters; returns 1 when it did.
 */
int RStripKppSuffix(char *name);
/* FUN_000cbb14 and FUN_000cbb52: values up to 30 stay, larger ones become rand() % 30. `rnd` is the rand() value drawn
 * only in the larger case. */
uint16_t RClampOrRandom30(uint16_t v, int (*rnd)(void));
/* FUN_000f24cc, FUN_000f488c, FUN_000f67f2: sets the shorts at +0xca and +0xdc of each of `count` child records to
   `value`. Here the children are a pair of short pointers per record. */
typedef struct RChildShorts {
    int16_t *a, *b;
} RChildShorts;
void RSetChildShorts(RChildShorts *kids, int16_t count, int16_t value);
/* FUN_000c62ae: replaces the owned object in *slot (the old one is released through `release` when it differs). */
void RSwapOwned(void **slot, void *obj, void (*release)(void *old));
#endif

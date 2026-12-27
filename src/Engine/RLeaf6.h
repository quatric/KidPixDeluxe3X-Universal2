#ifndef RLEAF6_H
#define RLEAF6_H
#include <stdint.h>
#include <stddef.h>

/* Sixth batch of small engine functions (see RLeaf.h to RLeaf5.h). The exchange helpers FUN_000afb38 (+0x2e),
 * FUN_000c0a74 (+0x36) and FUN_00107bea (+0x46) are RExchangeShort. */

/* FUN_000b7106: stores v unless it is -1; returns the old value. */
int16_t RExchangeUnlessMinus1(int16_t *slot, int16_t v);
/* FUN_000b7210 and FUN_000b72ac: stores v in *slot, clears *other, returns the old value. */
int16_t RExchangeAndClear(int16_t *slot, int16_t *other, int16_t v);
/* FUN_000b7897: appends ".kpx" to a name unless it already ends in it (a name of up to four characters always gets it).
 */
void RAddKpxSuffix(char *name);
/* FUN_000c0d14: stores v in *slot and clears *flag when it changed. */
void RSetResetShort(int32_t *slot, int16_t *flag, int32_t v);
/* FUN_000c0d70: packs h << 21 | s << 10 | b | c << 8 of a (h, s) pair, a byte and a ushort. */
uint32_t RPackHsv(const int16_t hs[2], uint8_t b, uint16_t c);
/* FUN_000c1af6: drops a use of a shared buffer (the short at +0x10); at 0 or below the buffer is freed and both words
 * cleared. */
typedef struct RSharedBuf {
    int16_t uses;
    void *data;
    uint32_t len;
} RSharedBuf;
void RSharedBufRelease(RSharedBuf *b);
/* FUN_000ed830 / FUN_000ed84c (kind 0x4653), FUN_000fb792 / FUN_000fb7b0 (kind 0x4656), FUN_000f467e / FUN_000f46a8
 * (0x48a8, 0x48a9): picks a size for a kind. */
int RSizeForFS(int16_t kind);        /* 0 when kind == 'FS', else 0x14 */
int RSizeForFS2(int16_t kind);       /* 0x14 when kind == 'FS', else 0x2d */
int RSizeForFV(int16_t kind);        /* 0x2d when kind == 'FV', else 0x37 */
int RSizeForFV2(int16_t kind);       /* 0x37 when kind == 'FV', else 0x41 */
int16_t RSizeFor48a8(int16_t kind);  /* 0x41 for 0x48a8, 0x57 for 0x48a9, else 0 */
int16_t RSizeFor48a8b(int16_t kind); /* 0x57 for 0x48a8, 99 for 0x48a9, else 0 */
/* FUN_000fccfc and FUN_000fcd26: a range {cur +0x1c, lo +0x1e, hi +0x20, count +0x24}: setting hi pulls lo and cur down
 * when hi < lo; setting lo pushes hi up when hi < lo. */
typedef struct RRange {
    uint16_t cur, lo, hi;
    int16_t count;
} RRange;
void RRangeSetHi(RRange *r, uint16_t v);
void RRangeSetLo(RRange *r, uint16_t v);
/* FUN_000fceee: a rect of doubles to shorts (truncating). */
void RRectDoubleToShort(const double in[4], int16_t out[4]);
/* FUN_00144fde and FUN_00145007: exchanges the two coordinates of a rect (out = {in[1], in[0], in[3], in[2]}). */
void RRectSwapXY(const int16_t in[4], int16_t out[4]);
/* FUN_00126a2a: cartesian to polar in shorts: length = (int)sqrt(x*x+y*y), angle = (int)atan2(y, x) (radians
 * truncated); both 0 for (0, 0). */
void RToPolar(int16_t x, int16_t y, int16_t *r, int16_t *theta);
/* FUN_0012d13e: a decay step: 0 when mult is 0, else (21 - min(20, (int)(short)f / unit)) * mult. */
int RDecayStep(float f, uint16_t unit, int16_t mult);
/* FUN_0013a8b8: two byte swapped shorts scaled by two floats into the last two floats of a record (the first two are
 * 0). */
void RScaleBE16Pair(float out[4], const uint16_t be[2], float sx, float sy);
/* FUN_0013b0d0: -1 becomes 0. */
int RMinus1ToZero(int v);
/* FUN_0014c9a5: ASCII upper case to lower case in place (including the terminator position); returns s. */
char *RToLowerAscii(char *s);
/* FUN_00145d95: writes a big endian image header: width, height, row bytes (rounded up to 4), depth code (4 for 24/32
   bit, 2 for 8 bit, else 3 with 0x0f00), the name (at +8, up to 31 characters), the byte count (rowBytes * height) at
   +0x10 and `extra` at +0x14, all big endian. The header is 0x18 bytes. */
void RBuildImageHeader(uint8_t h[0x18], uint16_t width, uint16_t height, int16_t depth, uint32_t extra,
                       const char *name);
/* FUN_00108b64: clears five 0x100 byte short tables (first entry 0, the other 127 entries 0xffff). */
void RInitFiveTables(int16_t *t0, int16_t *t1, int16_t *t2, int16_t *t3, int16_t *t4);
/* FUN_00107c0c: finds the range [starts[i], starts[i+1]) holding x in a 0x80 entry list (terminated by -1) and returns
 * values[i] (0 when none or past the end). */
int16_t RRangeLookup(const uint16_t starts[0x81], const int16_t values[0x80], uint16_t x);

/* Linked nodes with prev (+8), next (+0xc), id short (+0x10), data (+0x14) and flag short (+0x18); the owner's head
 * pointer is the first node and its own flag is at +0x1a. */
typedef struct RFlagNode {
    struct RFlagNode *prev, *next;
    int16_t id;
    void *data;
    int16_t flag;
} RFlagNode;
/* FUN_00149f48: true when the owner flag or any node's flag is set. */
int RFlagListAny(int16_t ownerFlag, RFlagNode *head);
/* FUN_00149f86: sets the owner flag; with `all` also every node's flag (walking back, then forward from the head). */
void RFlagListSet(int16_t *ownerFlag, RFlagNode *head, int16_t v, int16_t all);
/* FUN_001496a6: calls fn(data, id, ctx) for every node (from the head forward) that has data. */
void RFlagListEach(RFlagNode *head, void (*fn)(void *data, int16_t id, void *ctx), void *ctx);
#endif

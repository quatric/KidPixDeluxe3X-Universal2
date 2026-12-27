#ifndef RLEAF2_H
#define RLEAF2_H
#include <stdint.h>
#include <stddef.h>

/* Second batch of call-free engine functions (see RLeaf.h). */

/* FUN_001aea52: reads two big-endian shorts when at least 4 bytes remain and the first raw
   (unswapped) short is above 11. Returns 0 otherwise. */
int RReadBE16x2Checked(const uint8_t *src, uint32_t avail, uint16_t out[2], uint32_t *consumed);
/* FUN_001aeeb6: as RReadBE16Then32 but with a tag: stores a short and a long and sets tag 0xb. */
int RReadBE16Then32Tagged(uint16_t *tag, const uint8_t *src, uint32_t *avail, uint16_t *s, uint32_t *l, int *consumed);

/* FUN_00016cd4: next position of a stride walk; a negative stride walks from the far end. */
int32_t RWalkNext(int32_t base, int32_t stride, int16_t a, int16_t b);
/* FUN_0016dc64: Euclidean distance of two points, 0.0001 when they coincide. */
double RPointDistance(float x1, float y1, float x2, float y2);

/* Scale/offset float mappings: FUN_0000dd20 and FUN_0000dd76 map a float rect (x, y, w, h);
   FUN_0000def0 and FUN_0000df48 map a short point with rounding. sx,sy scale; ox,oy offset. */
void RMapRectF(float sx, float sy, float ox, float oy, const float in[4], float out[4]);
uint32_t RMapPointRound(float sx, float sy, float ox, float oy, const int16_t pt[2]);

/* std::copy / copy_backward of fixed-size records: FUN_00208378 (forward 32), FUN_00208322
   (backward 32), FUN_0020df9e (backward 20), FUN_0020a4f2 (backward 24). */
uint32_t *RCopyWords(const uint32_t *first, const uint32_t *last, uint32_t *dst, size_t recordWords);
uint32_t *RCopyWordsBack(const uint32_t *first, const uint32_t *last, uint32_t *dstEnd, size_t recordWords);

/* FUN_00275224: swaps a 20-byte big-endian header (four longs then two shorts at +0x10, +0x12)
   into out; returns 0x14 or 0 when src/dst are NULL or avail < 0x14. */
uint32_t RSwapHeader20(const uint8_t *src, uint8_t *dst, uint32_t avail);
/* FUN_0027336a: copies six words, reversing the three pairs when order == -1. */
void RCopyPairs3(const uint32_t in[6], uint32_t out[6], int order);
/* FUN_001d9b80: stores bytes as float fractions and returns the new flags (flags | 2). */
uint32_t RColorBytesToFloat(const uint8_t rgba[4], float out[4], uint32_t flags);
/* FUN_0023b17c: swaps the 16-bit halves of two packed words. */
void RSwapHalves2(uint32_t a, uint32_t b, uint32_t out[2]);
/* FUN_00062694: size (w, h) of a rect, with (0x1a, 0x1a) when either is zero. */
void RSizeOrDefault(int16_t left, int16_t top, int16_t right, int16_t bottom, int16_t *w, int16_t *h);
/* FUN_001e34a4: value of a counted selector: 0 uses the explicit count, 0x10000 counts the set
   bits of the mask, anything else the low 16 bits of the selector. */
uint32_t RSelectorCount(uint32_t selector, uint32_t mask, uint32_t explicitCount);
/* FUN_0024283b: pins a point into a rect, edges inclusive. */
void RPinInclusive(const int16_t rect[4], int16_t pt[2]);
/* FUN_00254128: out = a * b for 3x3 row-major double matrices. */
void RMatMul3(double out[9], const double a[9], const double b[9]);
/* FUN_0021201c: multiplies ints by a float in blocks of four, advancing `stride` ints after each
   one, until the pointer reaches `end`. */
void RScaleIntsStrided(int *first, const int *end, int stride, float factor);
/* Quicksort partition steps with a comparator: FUN_0002ab37, FUN_0008ed20, FUN_000a48ab
   (elements are compared by value against the pivot). Returns the split pointer. */
typedef int (*RLess32)(uint32_t a, uint32_t b);
uint32_t *RPartition32(uint32_t *first, uint32_t *last, uint32_t pivot, RLess32 less);
/* Binary searches with a comparator: FUN_001d3b66 (lower bound, less(elem, key)) and
   FUN_001d1e15 (upper bound, !less(key, elem)). */
uint32_t *RLowerBoundCmp(uint32_t *first, uint32_t *last, uint32_t key, RLess32 less);
uint32_t *RUpperBoundCmp(uint32_t *first, uint32_t *last, uint32_t key, RLess32 less);

/* Text-input key classes: FUN_00154b04, FUN_00154b70 and FUN_00153e5a (the last also takes flags
   and returns 4 when bit 0x1000 is set). `key` is the 16-bit key word (modifier byte high), `ch`
   the character: backspace is 1, the four cursor keys 0x1c..0x1f are 2, control codes 1, 4, 0xb,
   0xc and delete (0x7f) are 3, a printable character, return or tab gives 0, anything else 6. */
int RKeyClass(uint16_t key, uint16_t ch, uint32_t flags, int honourFlags);
/* FUN_0016be66: slope and intercept of the line through (x1,y1),(x2,y2); a vertical line gives
   slope 1048576 and intercept -x2 * 1048576. Arguments follow the decompile (p2=x1,p3=y1,p4=x2,p5=y2). */
void RLineSlopeIntercept(float x1, float y1, float x2, float y2, float *slope, float *intercept);
/* FUN_0014e262: moves a rect (l,t,r,b) so its centre sits on the point (h,v). */
void RRectCenterOn(int16_t rect[4], const int16_t pt[2]);
/* FUN_0020814e, FUN_0018fb66: median of three by comparator (values compared by less). */
uint32_t RMedian3(uint32_t a, uint32_t b, uint32_t c, RLess32 less);
/* FUN_00211faa: as RScaleIntsStrided for 16-bit values. */
void RScaleShortsStrided(int16_t *first, const int16_t *end, int stride, float factor);
/* FUN_0022a9c0: expands 8-bit indexed pixels to 16-bit through a 256-entry table. Strides are
   in bytes; rows are `height`, pixels per row `width`. */
void RBlitIndexed16(uint8_t *dst, const uint8_t *src, int16_t dstStride, int16_t srcStride, int16_t width,
                    int16_t height, const uint16_t table[256]);
/* FUN_00205320: wrapping tick accumulator. */
typedef struct {
    double last;
    double pad;
    double pad2;
    uint32_t limit;
    uint32_t accumulated;
} RClockAcc;
void RClockAccumulate(RClockAcc *c, double now);
/* FUN_00189a40: widens (min, max) by the y values (float at +4) of 12-byte vertices. */
void RUpdateYRange(const float *vertices12, size_t count, float *minY, float *maxY);
/* FUN_001e583e: walks QuickTime-style atoms (big-endian size and type). 'enda' stores payload[1]
   in *enda, 'frma' stores the big-endian long in *frma, a zero type ends the walk. Returns 0 when
   an atom is shorter than 8 bytes or the buffer runs out (the original has no length bound). */
int RWalkSoundAtoms(const uint8_t *buf, size_t len, uint32_t *frma, uint8_t *enda);
/* FUN_0027527c: validated 20-byte header swap: the second, third and fourth longs and the first
   short must be nonzero. */
int RSwapHeader20Checked(const uint8_t *src, uint32_t avail, uint8_t *dst);
/* FUN_001d3fa0: seek in an in-memory stream {base, position, size}. whence 0 start, 1 current,
   2 end. Returns the new offset, or -1 with *err = 22. */
typedef struct {
    uint32_t base, position, size;
} RMemStream;
int64_t RMemSeek(RMemStream *s, int32_t offset, int whence, int *err);

/* std::find over an array of 32-bit values (unrolled by four in the original): FUN_00005fa2,
   FUN_0003e472, FUN_000753d3, FUN_000a691b, FUN_000bfd32, FUN_000bfee2, FUN_001ba918.
   Returns the matching pointer or `last`. */
int *RFindWord(int *first, int *last, int value);
/* FUN_00169445: the same over 24-byte records, comparing their first word. */
int *RFindRecord24(int *first, int *last, int value);
/* FUN_0016e01a, FUN_0016ea52: distance from point (px,py) to the line through (x1,y1),(x2,y2),
   0 for a degenerate line. Argument order follows the decompile: x1,y1,x2,y2,px,py. */
float RPointLineDistance(float x1, float y1, float x2, float y2, float px, float py);
/* FUN_000732d6: reads a big-endian sound-header chunk into native fields. */
typedef struct {
    uint32_t rate;
    uint16_t f1c, f14, f28, f2c, f2e, f32, f30, f34;
    uint32_t f38;
} RSoundHeaderFields;
void RParseSoundHeader(const uint8_t *src, RSoundHeaderFields *out);

/* FUN_0022f474: converts a colour-table record to 256 RGB555/1555 entries. `pal` points at the
   record: byte +2 is the depth (16, 32 or other = 3 bytes per entry), byte +3 the last valid
   index, entries from +4. Entries above the last index are 0. */
void RPaletteTo1555(const uint8_t *pal, uint16_t out[256]);
/* FUN_0022f54a: the same record to 256 32-bit entries: depth 32 copies, depth 16 expands 5-bit
   channels (x * 255 / 31) with the top bit extended to the alpha byte, others pack the three
   bytes (note the original reads the bytes at +4,+5,+6 of a pointer that advances by 3). */
void RPaletteToARGB(const uint8_t *pal, uint32_t out[256]);
/* FUN_0014fc7d: finds the offsets of the first 0xDB and 0xC0 JPEG markers by the original's
   byte scan (0xFF fill skipping and zero-stuffing handling). Returns 1 when both are found. */
int RFindJpegMarkers(const uint8_t *buf, size_t len, size_t *dqtOffset, size_t *sofOffset);

/* memmove-based std::copy_backward / std::copy / vector::erase instantiations.
   copy_backward of word ranges: FUN_00005cfb and 51 identical copies (the byte count is the
   range length rounded down to a multiple of four); returns the new destination start.
   copy of bytes: FUN_00015505 and 30 copies (FUN_00040940, 0009697c, 0020323e, ...); returns
   dst + length. */
void *RMoveBackWords(const void *first, const void *last, void *dstEnd);
void *RMoveForward(const void *first, const void *last, void *dst);
/* vector::erase of a single element: FUN_00005e98 and 21 copies for 4-byte elements, FUN_0008f368
   for 2-byte ones. The vector header is {begin, end}; returns the erased position. */
typedef struct {
    uint8_t *begin;
    uint8_t *end;
} RByteVec;
void *RVecErase(RByteVec *v, uint8_t *pos, size_t elementSize);
/* FUN_001ab750: erases the range [first, last) of a vector of 4-byte elements; returns first. */
void *RVecEraseRange4(RByteVec *v, uint8_t *first, uint8_t *last);
/* FUN_001e4374: copies a counted record list ({count, 12-byte entries}), taking the smaller count. */
void RCopyCountedList12(uint32_t *dst, const uint32_t *src);

/* FUN_002084a6 (32 byte elements; the same template as FUN_0002abf7): std::__adjust_heap. Sifts the hole at `hole` down
   to a leaf choosing the child for which less(right, left) is false, moves the last element into a trailing one-child
   hole, then sifts `value` back up while less(parent, value). */
typedef int (*RHeapLess)(const void *a, const void *b);
void RAdjustHeap(uint8_t *base, size_t elem, long hole, long len, const void *value, RHeapLess less);
/* FUN_001d444c: drops one reference of a counted 'ROR M' block ({magic 0x4d524f52, count, destroy(ctx, block), ctx}).
   The count goes down even when the magic is wrong; destroy runs when it reaches 0. Returns 2 for NULL or a block
   without the magic, else 0. */
typedef struct RRefBlock {
    uint32_t magic;
    int32_t count;
    void (*destroy)(void *ctx, struct RRefBlock *block);
    void *ctx;
} RRefBlock;
#define RREF_MAGIC 0x4d524f52u
uint8_t RRefBlockRelease(RRefBlock *b);

/* FUN_001e3016: empties a growable buffer record. `own` is the byte at +4: when clear the data is freed, when set the
   data is only disowned (cleared). The `aux` block is freed (not NULLed) and the three counters and the length are
   zeroed. */
typedef struct RBuf {
    uint32_t length;
    uint8_t own;
    void *aux;
    void *data;
    uint32_t c4, c5, c6;
} RBuf;
void RBufReset(RBuf *b);

/* FUN_001e6074: on a counted list ({count, 12-byte entries}) any entry whose second or third word is 0 gets both set to
   0. Returns true for an empty list or when an entry was changed. */
int RNormalizeCounted12(uint32_t *list);
#endif

// Small pure helpers of the engine's geometry and compositing code, ported one for one from the decompiled i386
// functions (the original's field offsets are noted so the callers can be matched). Points are packed as the engine
// packs them: x in the low 16 bits, y in the high 16.
#ifndef RGEOMETRY_H
#define RGEOMETRY_H
#include <stdint.h>

// FUN_0000db6c and FUN_0000dc46 (the same code on two sets of fields): maps both corners of a rectangle (two packed
// points) by x' = x * sx + tx, y' = y * sy + ty, each rounded by adding 0.5 and truncating to 16 bits. db6c reads
// (+0x68, +0x6c, +0x78, +0x7c), dc46 (+0x60, +0x64, +0x70, +0x74).
typedef struct RScaleMap {
    float sx, sy, tx, ty;
} RScaleMap;
void RScaleMapRect(const RScaleMap *map, const int32_t corners[2], int16_t out[4]);

// FUN_001654ee (forward) and FUN_001655fc (back): maps a rectangle between two frames, x' = (x - ax) * scale + bx + 0.5
// (truncated), likewise y. The frame record: a (+4, +6) and b (+0xc, +0xe) origins as shorts, forward scales (+0x14,
// +0x18), back scales (+0x1c, +0x20).
typedef struct RRectMap {
    int16_t ax, ay, bx, by;
    float fwdX, fwdY, backX, backY;
} RRectMap;
void RRectMapForward(const RRectMap *m, const int32_t corners[2], int16_t out[4]);
void RRectMapBack(const RRectMap *m, const int32_t corners[2], int16_t out[4]);

// FUN_001279f0: blends one pixel (bytes 1 to 3 of the word; byte 0 is kept) toward a tint by a coverage amount, never
// brighter than it was (each channel is the smaller of the original and the blend). `coverage` is the stroke byte,
// `mask` an optional second byte (added in as mask / maskDiv, inverted first when maskInvert is set). mode 1: amount =
// coverage / (flatDiv * 254); otherwise amount = (coverage + mask part) / (254 if a mask else 0 + limit), 0 when limit
// is not above 0. The tint is at +0x110 to +0x112, flatDiv +0x196, maskInvert +0x17c, maskDiv +0x18a, limit +0x19c.
typedef struct RTintBlend {
    uint8_t tint[3];
    int16_t flatDiv, maskInvert, maskDiv;
    float limit;
} RTintBlend;
void RTintBlendPixel(const RTintBlend *b, uint8_t coverage, uint32_t *pixel, const uint8_t *mask, int mode);

// FUN_0016bcf0: least-squares line y = intercept + slope * x through the points [lo, hi) of an array of (x, y) float
// pairs. When all the x are equal (zero determinant) the line is the engine's near-vertical stand-in: slope 1048576 and
// intercept -1048576 times the x of point hi - 1.
void RLineFit(const float *xy, int lo, int hi, float *intercept, float *slope);

// FUN_0013c954: a w by h box (the two words given in the byte order of the file, so swapped here) placed at the middle
// of a bw by bh area (x = bw / 2, y = bh / 2 as integer halves), moved back so that it does not run past the area's
// right and bottom edges. out = x, y, w, h.
void RCenteredBox(uint16_t wBE, uint16_t hBE, int16_t bw, int16_t bh, float out[4]);

// FUN_001c3557 (an Objective-C method, convertHSB:toRGB:): converts hue, saturation, value (floats in 0 to 1, in place)
// to red, green, blue. The hue times 6 above 5 wraps by 6, so it runs from -1 to 5 and the branches handle the negative
// sector too; zero saturation gives grey.
void RHsbToRgb(float v[3]);

// FUN_002692fe (16 bit), FUN_00269431 and FUN_0021207e (64 bit): scale every element of a strided run by a float, in
// groups of four elements `stride` apart, the run being [first, end) stepping four strides at a time. 16 bit results
// truncate, 64 bit ones round to nearest (ROUND).
void RScaleStrided16(int16_t *first, const int16_t *end, int stride, float scale);
void RScaleStrided64(int64_t *first, const int64_t *end, int stride, float scale);

// FUN_002072c8: fills `count` floats (pairs of equal values) with a linear ramp: one ramp from a to b, step (b - a) /
// count per pair of floats advanced by twice the step, or, in the two part mode (mode 2), a to `mid` over the first
// half and `mid` to b over the rest (mid is the constant at PTR_DAT_003848bc, which holds 0.0 in this build).
void RRampFill(float *dst, unsigned count, float a, float b, int mode, float mid);

// FUN_0009f100: writes a timing record as the comma separated text "%u,%u,%u,%u,%u,%u,%u,%2.1f,%u,%u" (the field order
// is the binary's). The record is eight 16 bit words with a float over words 4 and 5: a, b, c, d, rate (float), e, f.
// The third number is the rate as an unsigned count (negative becomes 0, 0 becomes 1); when c is 30 the fifth is 4 and
// the ninth 30, otherwise both are c. Returns the length.
typedef struct RTimingRecord {
    uint16_t a, b, c, d;
    float rate;
    uint16_t e, f;
} RTimingRecord;
int RFormatTimingRecord(const RTimingRecord *r, char *out, unsigned size);

// FUN_0009f2fc: reads the text RFormatTimingRecord writes (sscanf "%u,%u,%u,%u,%u,%u,%u,%f,%u,%u,") back into a record.
// Missing fields keep the defaults 1, 1, 0 (a, b, the count), `defaultE` (the byte at PTR_DAT_00384324 in the binary),
// 0 for the others; a zero rate takes the count; a zero ninth or tenth number takes the fifth or sixth. A NULL text
// gives the defaults. Always returns 0.
int RParseTimingRecord(RTimingRecord *r, const char *text, uint8_t defaultE);

// FUN_002735da: the affine map (a, b, c, d, tx, ty with b = c = 0) taking the source rectangle (sx0, sy0, sx1, sy1)
// onto the destination one, the scale being 1 when the source is flat in that direction. Arguments follow the binary:
// dst x0, y0, x1, y1 then src x0, y0, x1, y1.
void RAffineFromRects(float out[6], int dx0, int dy0, int dx1, int dy1, int sx0, int sy0, int sx1, int sy1);

// FUN_002076f4 is RRampFill with mid = 1.0 (the two part ramp runs a to 1, then 1 to b).

// FUN_00017982: steps the three colour bytes of a tool by 8, saturating: up to 255 when `darken` is 0 (the field at
// +0x1ca), down to 0 otherwise.
void RStepColor(uint8_t rgb[3], int darken);

// FUN_0002c2f0: the scroll position update of a list or scroll view after a click at `value` (0 up to max - 1; outside
// it nothing happens but the final notify). unit * count is the page. mode 0 pages toward the click: before the
// position it steps back one page (not below 0), past a page beyond it steps forward to the page that holds the click
// (at most max - page); a different mode jumps so that the click is at the start of a unit (value - value % unit), at
// most max - page. Returns 1 when the position changed in a way that makes the view redraw (the +0x24 slot); the final
// +0x6c(7) notification fires whenever `value` was in range, reported through *notify.
int RScrollPage(short max, short *pos, short value, short mode, short unit, short count, int *notify);

// FUN_0001ba28: the selection-marking invert. Unless the pixel's low byte is already the key (+0x19c), the colour bytes
// 1 to 3 are saved (+0x113 to +0x115) and the pixel becomes their complements with the key as the low byte.
// FUN_0001ba9e is the same on a source and a destination pixel pair: when the destination's low byte is the key it
// saves the source's colour and writes the source's complement over the destination with a second key byte (+0x19d).
void RInvertUnlessKey(uint8_t saved[3], uint8_t key, uint32_t *pixel);
void RInvertOverKey(uint8_t saved[3], uint8_t keyIn, uint8_t keyOut, uint32_t source, uint32_t *dest);

// FUN_0001ad48 and FUN_00016d26: where a copy over a 32 bit bitmap starts. `base` is the bitmap's first byte (+0x164)
// and `rowBytes` its row step (+0x168, negative for a bottom-up bitmap, when the start moves down by height rows
// first), then y rows and x pixels are added. FUN_00016d26 also gives the pixel count of the row run: (rowBytes / 4 -
// (right - left) ... as the binary computes it, returned through *runPixels (a 16 bit value).
long RBitmapStart(long base, long rowBytes, int height, int y, int x);
long RBitmapStartRun(long base, long rowBytes, int height, int y, int x, int width, int bitmapRowBytes, int left,
                     int right, unsigned short *runPixels);

// FUN_00039a96: where the next window opens. `screen` is the usable area (left, top, right, bottom as two packed words
// at +0x6c and +0x70 of the host). A position of
// (-1, -1) means the first window: centred in the area (x = (left + right) / 2 - w / 2 and the same for y, C division).
// Otherwise the previous position steps 20 down and right and is kept while the window still fits (w < right - x and h
// < bottom - y), else it starts again at the area's top left.
void RCascadePlace(const short screen[4], short pos[2], short w, short h);

// FUN_0018776c: whether a copy from rectangle (p4, p5) to rectangle (p2, p3) is NOT valid inside `bounds` (left, top,
// right, bottom): true when any corner lies outside the bounds or the two rectangles differ in width or height. Corners
// are packed points (x low, y high).
int RCopyRectsInvalid(const short bounds[4], int32_t tl1, int32_t br1, int32_t tl2, int32_t br2);

// FUN_0018ba6b: the rectangle (tl, br) moved by `offset` (packed point); with `centre` the move is made from the
// rectangle's centre: the offset is `centre` plus the offset minus the rectangle's middle (C division). Returns the new
// corners in out[0], out[1].
void RRectPlace(int32_t tl, int32_t br, int32_t offset, const short *centre, int32_t out[2]);

// FUN_0022ad33: copies rows of bytes, skipping the zero bytes of the source (zero is transparent), `width` bytes by
// `rows` rows.
void RCopyRowsTransparent(uint8_t *dst, const uint8_t *src, int dstStride, int srcStride, unsigned width, int rows);

// FUN_000ff9d4: the three counts a mode number selects (5, 6, 7, 8; any other mode is 1, 1, 1) and `flag` (the host's
// +0x2c word) switching 5 and 8: out = a, b, c.
void RModeCounts(int mode, int flag, int out[3]);

// FUN_002429e1: the union of two rectangles (left, top, right, bottom shorts) into the first, treating a rectangle with
// right <= left or bottom <= top as empty: both empty gives (0, 0, 0, 0), one empty gives the other, otherwise the
// bounding rectangle.
void RRectUnion(short a[4], const short b[4]);

// FUN_0022732c (32 bit links) and FUN_0022bc7a (16 bit links): moves node `index1` (1 based) of an array-linked pool
// from the used list to the free list. Nodes are {next, prev, flag} (12 bytes) in the first form and {next, prev, 0, 0}
// shorts (8 bytes) in the second. The used list's head and the free list's head are indexes (-1 for none); the node's
// flag(s) are cleared, the used list is relinked around it (a head node's successor becomes its own predecessor and the
// head), and the node is pushed on the free list.
typedef struct RPool32 {
    int unused0, usedHead, freeHead;
    int *nodes;
} RPool32;
void RPool32Free(RPool32 *p, int index1);
typedef struct RPool16 {
    short unused0, usedHead, freeHead;
    short pad;
    short *nodes;
} RPool16;
void RPool16Free(RPool16 *p, short index1);

// FUN_00164a10 and FUN_00164988: a 2D affine transform (a, b, c, d, tx, ty) with its inverse (CGAffineTransformInvert),
// and a point mapped through it: x' = a x + c y + tx (minus 1 when the host's mode word is 1) and y' = b x + d y + ty,
// both truncated to 16 bits and packed (x' low, y' high).
typedef struct RAffine {
    float a, b, c, d, tx, ty;
} RAffine;
void RAffineInvert(const RAffine *m, RAffine *inv);
int32_t RAffineMapPoint(const RAffine *m, int mode, short x, short y);

// FUN_00187846: clears (to zero) a width by height block of 32 bit pixels in a bitmap (`step` bytes between pixels,
// `rowBytes` between rows). The binary first takes width = min(width of the first rectangle, width of the second) and
// the same for the height, and does nothing when either is 0; that part belongs to the caller here.
void RClearRect32(uint8_t *base, int step, int rowBytes, short width, short height);

// FUN_002428f4: whether two rectangles (left, top, right, bottom shorts) are the same, two empty ones (right <= left or
// bottom <= top) counting as the same.
int RRectsEqual(const short a[4], const short b[4]);

// FUN_00079e9c: which of two rectangles a point is in: 0x3a9 for the first (left, top, right, bottom), 0x3aa for the
// second, 0xffff for neither (the binary stores this as the host's hit field). The point is packed (x low, y high); the
// first rectangle wins where they overlap.
unsigned short RHitTwoRects(const short first[4], const short second[4], int32_t point);

// FUN_0022aaa0: copies rows of 8 bit indexes to 16 bit pixels through a 256 entry palette, skipping index 0
// (transparent): `width` pixels by `rows` rows, the destination rows `dstStride` bytes apart and the source rows
// `srcStride` bytes apart.
void RCopyRowsPalette16(uint16_t *dst, const uint8_t *src, int dstStride, int srcStride, int width, int rows,
                        const uint16_t palette[256]);
#endif

// Pure codecs and format converters of the engine, ported from the decompiled i386 functions.
#ifndef RCODEC_H
#define RCODEC_H
#include <stdint.h>
#include <stddef.h>

// FUN_00226be9 (swapped = 0) and FUN_001b840b (swapped = 1): the engine's LZSS decoder. The input is groups of a flag
// byte and up to eight items, lowest flag bit first: bit 1 a literal byte, bit 0 a 16 bit reference whose top six bits
// plus 3 are the length (3 to 66) and whose low ten bits plus 0x42 (mod 1024) are a position in the 1024 byte window of
// the last output (the window is the output itself: position p means the byte whose output index has the low ten bits
// p, the latest such). The word is little endian in the first variant and big endian in the second. A flag byte of 0xff
// with room for eight more bytes copies eight literals at once; the second variant byte-reverses each four of them on
// that path (as the binary does, on its 32 bit stores). Decodes `size` bytes (the last item is cut to fit) and returns
// 0; the window before the first 1024 bytes reads as zeros.
int RLzssDecode(uint8_t *out, const uint8_t *in, uint32_t size, int swapped);

// FUN_001e4b76: describes an audio stream (an AudioStreamBasicDescription as 8 + 4 * 4 + 4 + 4 + 4 + 8 bytes: rate,
// format id, flags, bytes per packet, frames per packet, bytes per frame, channels, bits per channel) as the sound
// description the engine uses: out[0] = 0, out[1] = the format code, the channel count and sample size (16 bit values
// at byte offsets 8 and 10 of out), out[3] = the rate as 16.16 fixed, out[4..6] = 0. For linear PCM the code is chosen
// from the bit depth and flags with the binary's constants (0x4e4f4e45 "NONE", 0x72617720 "raw ", 0x74776f73,
// 0x736f7774, 0x696e3234, 0x696e3332, 0x32336e69, 0x666c3332, 0x666c3634, 0x32336e69); a non-PCM format id is passed
// through with its flags in out[0]. Returns 0, 0xffffd58c for an unknown flag word, or 0 with the code left 0 where the
// binary leaves it (e.g. 24 bit data that is not signed).
typedef struct RAudioFormat {
    double rate;
    uint32_t formatID, flags, bytesPerPacket, framesPerPacket, bytesPerFrame, channels, bitsPerChannel;
} RAudioFormat;
uint32_t RSoundDescriptionFromFormat(const RAudioFormat *f, uint32_t out[7]);

// FUN_001e3084: whether two stream descriptions can stand for each other, a zero field in either meaning "any". The
// rates must be equal when both are set. For linear PCM the flag words are compared after the flags that do not matter
// are masked: the top bit; the packed bit (0x10) when both are packed-high (8); the float bit's partner (4, big endian)
// when both are float (1); the signed bit (2) when the depth is 8 bits or less and the data is aligned high (8); and
// the non-interleaved bit (0x20) when both have fewer than two channels.
int RAudioFormatMatches(const RAudioFormat *a, const RAudioFormat *b);

// FUN_0017f9d6 and FUN_0017f87c (the same code twice, std::rotate on 32 bit words): rotates [first, last) left so that
// `middle` becomes the first word.
void RRotateWords(uint32_t *first, uint32_t *middle, uint32_t *last);

// FUN_0022ab8a: copies `rows` rows of `width` bytes from src (row step srcStride) to dst (row step dstStride), forward,
// the way the binary's unrolled copy does.
void RCopyRows(uint8_t *dst, const uint8_t *src, int dstStride, int srcStride, unsigned width, int rows);

// FUN_0009a691: the resource type the engine files an imported media file under, from the file's four character type:
// sounds (AIFC, AIFF, AU, CDDA, ALAW, M4A, M4B, M4P, MPG3, Mp3, RMAP, SND, ULAW, WAVE) 'tWAV' (0x74574156), movies
// (MooV, mpeg, mpg4) 'tMOV' (0x744d4f56), pictures (.SGI, BMPf, GIFf, JPEG, PICT, PDF, PSD, PNGf, TIFF, TPIC) 'tBMP'
// (0x74424d50), or 'tMBM' (0x744d424d) when `masked` is 1, Flash (SWFL) 'tSWF' (0x74535746), anything else 'nTyp'
// (0x6e547970).
uint32_t RMediaResourceType(uint32_t fileType, int masked);

// FUN_0014fed1: reads a JPEG start-of-frame segment. `seg` points at the segment (its length word first, big endian),
// and the image's height and width (words at +3 and +5, big endian) and component count (byte at +7) are read. With
// both sizes non-zero and 3 or 4 components the depth is 32, with 1 component 40 (grey), otherwise the result is -50.
// Returns the offset of the next segment (the length word's value) in *next and fills the three outputs; skip != 0 only
// skips the segment. Returns 0 or -50; width or height 0 leaves the outputs untouched.
int RJpegReadFrame(const uint8_t *seg, int skip, unsigned *width, unsigned *height, unsigned *depth, unsigned *next);

// FUN_00100cf8: the butterfly passes of an in-place FFT over complex doubles (re, im pairs). `data` holds n values
// already in bit-reversed order, and twiddle[s] points at the 2^(s-1) factors of stage s (s = 1 .. stages): for each
// group the factor multiplies the second half and the pair becomes the sum and the difference. Returns 0.
int RFftButterflies(double *data, unsigned n, double *const *twiddle, unsigned stages);

// FUN_001d660a: reads `n` (0 to 32) bits, most significant first, from a byte stream. State: the buffer start (+0), its
// size (+4), the current byte pointer (+8), the byte whose copy is cached (+0xc, cache at +0x11), the bit offset in the
// current byte (+0x10) and the status (+0x14: 0 ok, 1 at the end, 2 overrun, sticky). Returns the status; the value is
// stored only when n is not 0 and the read succeeded.
typedef struct RBitReader {
    const uint8_t *start;
    long size;
    const uint8_t *cur, *cached;
    uint8_t bit, cache;
    int status;
} RBitReader;
int RBitRead(RBitReader *r, uint32_t *value, unsigned n);

// FUN_001d671e: reads `n` bits as a two's complement value (sign extended from bit n - 1). Returns the status; the
// value is stored only on success.
int RBitReadSigned(RBitReader *r, int32_t *value, unsigned n);

// FUN_001d6c90: reads a transform record from a bit stream: a flag bit (scale), a flag bit (rotate), a 4 bit field
// width w, then, when the scale flag is set, 3 (4 when `four` is non-zero) signed w-bit values into out[0..3];
// out[0..3] otherwise stay 0x100 (the unit scale). Then the same for the rotate flag into out[4..7] (they stay 0
// without it, the values unread being 0). A bit reader error is returned at once and nothing is stored.
int RBitReadMatrix(RBitReader *r, int16_t out[8], int four);

// FUN_001db05e: reads one shape edge and hands it to `cb(tag, values, size, ctx)`, returning the callback's result (2
// on any bit reader error). The field width is (flags & 15) + 2. Without bit 0x10 of `flags` it is a curve ('curv', 4
// floats, size 16: four signed values). With it it is a line ('line', 2 floats, size 8): a general flag bit; if clear,
// a vertical flag bit and one signed delta (vertical: x = 0, y = delta; otherwise x = delta, y = 0); if set, signed x
// then signed y.
typedef unsigned (*REdgeCallback)(uint32_t tag, const float *values, unsigned size, void *ctx);
unsigned RReadEdge(RBitReader *r, unsigned flags, REdgeCallback cb, void *ctx);

// FUN_0011f34c: the box a drag leaves, from the anchor (ax, ay) and the pointer (x, y), with the box size limits (maxW,
// maxH) the tool keeps at +0x114 and +0x116. Ported literally: tooWide = maxW <= |x - ax|, near = |y - ay| < maxH; the
// horizontal side takes the box from the anchor to x, or a width of maxW when the pointer is nearer than that (on the
// left of the anchor the pointer is replaced by anchor - maxW when it is nearer, on the right the right edge is anchor
// + maxW when it is farther); the vertical side takes y or a height of maxH when |y - ay| < maxH, in the same way
// mirrored.
typedef struct RDragBox {
    short left, top, right, bottom;
} RDragBox;
void RDragBoxFor(RDragBox *box, short ax, short ay, short maxW, short maxH, short x, short y);

// FUN_00234799: paints `value` into a byte bitmap wherever a one bit is set in a 1 bit mask. The mask rows are 32 bit
// words read most significant bit first, a row `maskStride` bytes after the last, starting `skip` bits into the first
// word; the bitmap rows are `dstStride` bytes apart; `width` pixels by `rows` rows.
void RExpandBits(uint8_t *dst, const uint32_t *mask, int dstStride, int maskStride, int width, int rows, int skip,
                 uint8_t value);

// FUN_001f90ae: the default stream description of the engine's output: 44100 Hz linear PCM, flags 0x29, 4 bytes per
// packet, 1 frame per packet, 4 bytes per frame, 2 channels of 32 bits.
void RDefaultAudioFormat(RAudioFormat *f);

// FUN_001d262e: finds and checks the end of central directory record of a zip archive held in memory (`buf`, `size`).
// It scans backward from size - 22 (no further back than 64 KB from the start) for the signature 0x06054b50. The record
// is accepted when its entry counts are equal and not 0, the directory size and offset are not 0, offset + size is
// where the record sits and the comment length makes the record end the archive exactly. A signature found at the
// lowest scanned position, or any failed check, ends the search with 0. On success fills the entry count, directory
// offset and size and returns the record's length (22 + comment).
typedef struct RZipEnd {
    short entries, pad;
    int offset, size;
} RZipEnd;
int RZipFindEnd(RZipEnd *out, const uint8_t *buf, uint32_t size);

// FUN_002732bc: applies a gain and an offset to four bytes: out = clamp(offset[i] + (byte[i] * gain[i] >> 8), 0, 255),
// params being four gains then four offsets (shorts).
void RGainOffset4(uint8_t px[4], const short params[8]);

// FUN_00163c13: finds the hot spot record (tag 0x10) in a tag list that starts 0x1a bytes into the header (each tag one
// byte, then a length byte covering the tag and the length; tag 0 ends the list; a tag 0x10 of length 0 is skipped as
// two bytes) and gives the offsets: x = -word at +4, y = -word at +6 (big endian), and the size left over: width = word
// at header +0x10 minus x, height = word at +0x12 minus y (big endian). All four stay 0 when there is none.
void RHotspotFromHeader(const uint8_t *header, short *x, short *y, short *w, short *h);

// FUN_000fcd9a (shrink) and FUN_000fce46 (grow): fits rectangle `inner` (left, top, right, bottom) to the aspect ratio
// of `outer`. Shrink keeps `inner`'s edges and trims the long side equally from both ends (half of the excess, rounded
// up when the excess has the 0x8000 bit); grow adds the same on the short side.
void RAspectShrink(const short inner[4], const short outer[4], short out[4]);
void RAspectGrow(const short inner[4], const short outer[4], short out[4]);

// FUN_0020820a: exchanges two 32 byte records.
void RSwap32Bytes(uint32_t a[8], uint32_t b[8]);

// FUN_001d6520: advances a bit reader to the next multiple of `n` bits (counted from the start of the buffer); the
// status becomes 2 when that is past the end. Returns the status (an already set status is kept).
int RBitAlign(RBitReader *r, unsigned n);

// FUN_002693a0 (32 bit, truncating): the strided scale of RScaleStrided16 / 64 for 32 bit elements.
void RScaleStrided32(int32_t *first, const int32_t *end, int stride, float scale);

// FUN_002038f4: sets the channel count of a stream description and recomputes its byte sizes: the per-channel size is
// bytesPerFrame / channels (for linear PCM that is not marked non-interleaved, bytesPerFrame itself), or (bits + 7) / 8
// when that is 0. Frames per packet becomes 1. With `interleaved` the frame and packet sizes are that times `channels`
// and the non-interleaved flag (0x20) is cleared, otherwise they are the per-channel size and the flag is set.
void RAudioSetChannels(RAudioFormat *f, uint32_t channels, int interleaved);

// FUN_00153dda and FUN_00154db2: character classes of the text editing (caret movement) code. `key` is the key word (a
// zero high byte means a control key: 8 gives 1, 0x1c to 0x1f give 2, and 1, 4, 11, 12 and 0x7f give 3; anything else
// goes on to classify the character). `ch` is the 16 bit character: a control character (below 0x20 other than 9 and
// 13, or 0x7f) is class 6; for FUN_00153dda a digit is class 0 and every other character 5; for FUN_00154db2 the
// separators (tab, space, quote, parentheses, * + , - . /, : ; = ?, [ ], { }) are class 5 and every other character 0.
int RCharClassDigits(unsigned short key, unsigned short ch);
int RCharClassWord(unsigned short key, unsigned short ch);

// FUN_001555b3: the offset of a four character tag in a chunked file image (the search starts at offset 12 and ends 3
// bytes before `size`), or 0 when it is absent. The tag is given as a 32 bit number, first character in the top byte.
unsigned RFindTag(const uint8_t *buf, unsigned size, uint32_t tag);

// FUN_0014c8d4: writes a non-negative number as decimal digits and a terminating 0 (the digits are taken with 16 bit
// arithmetic as the binary does).
void RUtoa(int value, char *out);

// FUN_0008d75e: the 1 based positions of the non-zero entries of a table of `n` shorts, as a 0 terminated array written
// to `out` (which holds n + 1 shorts); returns the count. The binary returns a new array, or none when every entry is
// zero.
int RNonZeroIndices(const short *table, short n, short *out);

// FUN_001ef68a: whether a stream description is 32 bit float linear PCM in the shape the engine can use directly:
// format 'lpcm', one frame per packet, bytes per packet equal to bytes per frame, the float bit set and the signed bit
// clear, 32 bits, interleaving matching `expectInterleaved` (1: the non-interleaved flag clear, otherwise set) and the
// packet four bytes per channel.
int RAudioIsPlainFloat32(const RAudioFormat *f, int expectInterleaved);
#endif

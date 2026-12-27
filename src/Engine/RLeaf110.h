#ifndef RLEAF110_H
#define RLEAF110_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"

/* Hundred-and-tenth batch: string-representation destructors, ring and element teardown, tag-dump line printers, a quad
 * formatter, Objective-C dealloc, init and delegate helpers. dispose(rep) is called with the address of a std::string's
 * representation header (word at the string minus 0xc). */
typedef void (*RTagBase110)(void);
typedef uint64_t (*RCall64_110)(uint32_t a, uint32_t b);

/* FUN_001d1fc8: word p + 8 set: rel(word p + 8); dispose(word p - 0xc). */
void RDisposeOwned(const RGuest70 *g, uint32_t p, RCall8 rel, RCall8 dispose);
/* FUN_001d35b8: short p + 0x14 and word p + 0x20 set: delArr(word p + 0x20); dispose(word p + 4 - 0xc); dispose(word p
 * - 0xc). */
void RDisposeTwoStrings(const RGuest70 *g, uint32_t p, RCall8 delArr, RCall8 dispose);
/* FUN_00276b7f: dispose(word a - 0xc) for the twenty words at gb + 0x4c down to gb. */
void RDisposeStringTable(const RGuest70 *g, uint32_t gb, RCall8 dispose);
/* FUN_001d3424: begin and end words of p: dispose(word e - 0xc) for each element of 0x20 bytes; then tail(p). */
void RDisposeElements(const RGuest70 *g, uint32_t p, RCall8 dispose, RCall8 tail);
/* FUN_000045d2: ring at p + 4: every node freed (del) along word +0 until p + 4; dispose(word p - 0xc). */
void RFreeRingAndString(const RGuest70 *g, uint32_t p, RCall8 del, RCall8 dispose);
/* FUN_001dab16, FUN_001dbc66: base(); emit(pad) (skipped when null, where the stream would go bad); emit(label); when
 * pad is set: emit newline. */
void RTagLine(const char *pad, const char *label, void (*emit)(const char *s), RTagBase110 base);
/* FUN_001dcbb6: "{a, b, c, d}" with the four unsigned values; returns the length. */
int RFormatQuad(unsigned long a, unsigned long b, unsigned long c, unsigned long d, char *out, unsigned size);
/* FUN_001c2e13 (GLTextureName dealloc): word self + 4 set: delTex(1, self + 4); then superDealloc(self). */
void RDeleteTextureName(const RGuest70 *g, uint32_t self, RCall8 delTex, RCall8 superDealloc);
/* FUN_001d0d0e (KPParserDelegate initWithAnalizer:): r = superInit(self); r set: word r + 4 = analizer; returns r. */
uint32_t RInitWithAnalizer(const RGuest70 *g, uint32_t self, uint32_t analizer, RCall8 superInit);
/* FUN_0014dc0e: (first, last) = range(a, b) as the low and high words; steps first with next() until it equals last;
 * returns the step count. */
int RTreeDistance(uint32_t a, uint32_t b, RCall64_110 range, uint32_t (*next)(uint32_t node));
/* FUN_001036d6: st = find(a, name, 1, -1, -1, cap - 1, buf, &len, &out); st == 0: byte buf + len = 0 and word outp =
 * out when outp is set; returns st. */
int RFindFontNameTerm(const RGuest70 *g, uint32_t a, int32_t cap, uint32_t buf, uint32_t name, uint32_t outp,
                      uint32_t scratch,
                      int (*find)(uint32_t a, uint32_t name, int32_t cap1, uint32_t buf, uint32_t lenp, uint32_t outp));
/* FUN_0000f6ea: key set and cmp(key) == 0: rem(a, b), rem(a, b). */
void RRemoveObserverIfMatch(uint32_t a, uint32_t b, uint32_t key, int (*cmp)(uint32_t key),
                            void (*rem)(uint32_t a, uint32_t b));
/* FUN_001a0e18: word self + 184 |= 2; bit 4 clear: onMain(self). */
void RRecordingDidFinish(const RGuest70 *g, uint32_t self, RCall8 onMain);
/* FUN_001a1f4d: word self + 148 == output and bit 4 of word self + 184 clear: finish(self). */
void RFinishRecordIfNeeded(const RGuest70 *g, uint32_t self, uint32_t output, RCall8 finish);
/* FUN_001fd6d2, FUN_001fd9b6: word self + delegateOff = d; word self + 8 == 0: cb = alloc(8), ctor(cb, self), word self
 * + 8 = cb, word target(word self + 4) = cb. */
void RSetPlayerDelegate(const RGuest70 *g, uint32_t self, uint32_t d, uint32_t delegateOff, RCall8 alloc, RCall8 ctor,
                        uint32_t (*target)(uint32_t player));
#endif

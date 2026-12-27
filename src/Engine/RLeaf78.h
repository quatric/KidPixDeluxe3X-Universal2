#ifndef RLEAF78_H
#define RLEAF78_H
#include <stdint.h>
#include <stddef.h>
#include "RLeaf70.h"

/* Seventy-eighth batch: hand-ported forwarding wrappers that compute or reshape their arguments (the forward class of
 * docs/function_classes.md). The callee is passed in as call(a, b, c, d, e, f, g, h) with unused arguments zero; guest
 * fields go through the RGuest70 accessor. */
typedef uint32_t (*RCall8)(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g,
                           uint32_t h);

/* FUN_00044f42, FUN_00044f5e: call(global, rest) with the caller's remaining arguments; FUN_00044f7a: the 64-bit value
 * at the address call(global) returns. FUN_00165a12: call(global). */
void RFwdGlobalRest(uint32_t global, uint32_t rest, RCall8 call);
uint64_t RFwdGlobalWide(const RGuest70 *g, uint32_t global, RCall8 call);
/* FUN_000c72a0 (obj + 0x210), FUN_000d0400 (obj + 4), FUN_001ab6be (obj + 0xc): call(obj + off, rest). FUN_001d77a4:
 * call(p, p, rest). FUN_00170024: call(p, rest). FUN_0024f0f6: call(p, 4, rest). */
void RFwdFieldRest(uint32_t obj, uint32_t off, uint32_t rest, RCall8 call);
void RFwdTwiceRest(uint32_t p, uint32_t rest, RCall8 call);
void RFwdRestAfterKind(uint32_t p, uint32_t kind, uint32_t rest, RCall8 call);
/* FUN_000745d0: i = call(word +0x50, word +0x54, rest); returns (i - word +0x50) >> 2. */
int RFwdIndexOf(const RGuest70 *g, uint32_t obj, uint32_t rest, RCall8 call);
/* FUN_0008243c: call(word +500, item, obj). FUN_000d240e: call(word +200, word +0xa0, word +0xa4). FUN_000a18be:
 * call(word +0x268, a, b, 1). FUN_000a18ee: call(word +0x268, 1). */
void RFwdSelfWord500(const RGuest70 *g, uint32_t obj, uint32_t item, RCall8 call);
void RFwdOwnerPair(const RGuest70 *g, uint32_t obj, RCall8 call);
void RFwdPane268(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, RCall8 call);
void RFwdPane268One(const RGuest70 *g, uint32_t obj, RCall8 call);
/* FUN_00028890, FUN_0003170c: the short result of call(a, b, c, d). FUN_00082834: the short result of call(s, obj +
 * 0x74). FUN_0016f0ea: the short result of call(0xe10, 0xe11). FUN_001ae23c: the short result of call(word +0x3c,
 * a..e). */
int RFwdShort4(uint32_t a, uint32_t b, uint32_t c, uint32_t d, RCall8 call);
int RFwdShortField74(uint32_t obj, int16_t s, RCall8 call);
int RFwdShortConst(RCall8 call);
int RFwdShortFromLink(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e,
                      RCall8 call);
/* FUN_00086f4e: call(a, b), returns 0. FUN_0022c9d8: call(0x2a73), returns 0. FUN_000c7995: call(item, obj + 8),
 * returns 0. FUN_001d9a12: call(item, obj + 10), returns 0. */
uint32_t RFwdReturnZero(uint32_t a, uint32_t b, RCall8 call);
uint32_t RFwdConstZero(RCall8 call);
/* FUN_0009f87c: call(obj + 0xe4, short, 0). */
void RFwdField0xe4(uint32_t obj, int16_t s, RCall8 call);
/* FUN_00121b4e: call(1, short +0x188 + 1) * 255.0. FUN_0016f0c2: the 64-bit value at obj + 0x1c + call(0, 7) * 8. */
double RFwdScaled255(const RGuest70 *g, uint32_t obj, RCall8 call);
uint64_t RFwdWideAt(const RGuest70 *g, uint32_t obj, RCall8 call);
/* FUN_0013915e: call(s2, s3, word +0x110, global, 8, 0). */
void RFwdWithGlobal(const RGuest70 *g, uint32_t obj, int16_t s2, int16_t s3, uint32_t global, RCall8 call);
/* FUN_001d347e: call(p1, rec, word rec + 0x14, rec + 0x18, rec + 0x10, short rec + 8, a, b). FUN_001d4435: call(word at
 * p), returns 0. */
void RFwdRecordFields(const RGuest70 *g, uint32_t p1, uint32_t rec, uint32_t a, uint32_t b, RCall8 call);
uint32_t RFwdDerefZero(const RGuest70 *g, uint32_t p, RCall8 call);
/* FUN_001f40be: the word at call(p, 0) + 0x50; FUN_001f40dc: the 64-bit value at call(p, 0) + 0x34. */
uint32_t RFwdWord50(const RGuest70 *g, uint32_t p, RCall8 call);
uint64_t RFwdWide34(const RGuest70 *g, uint32_t p, RCall8 call);
/* FUN_001f6662: call(obj + vbase) | 4; FUN_002159ac: call(p) | 0x20008000; FUN_001f67b0: call(obj + vbase, a..e). */
uint32_t RFwdOrFlag(uint32_t value, uint32_t flag);
void RFwdVirtualBaseArgs(const RGuest70 *g, uint32_t obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e,
                         RCall8 call);
/* FUN_001faa3c: (call(0, 0x402e0000, wide at obj + vbase + 100) + 0x1ff) & 0xfffffe00. */
uint32_t RFwdRoundUp512(const RGuest70 *g, uint32_t obj, RCall8 call);
/* FUN_001fab68 (v = 0x3f000000, returns 0.5) and FUN_001fabcc (v = p): call(word +0x14, 0, 0, 0, v, 0). */
void RFwdPaneVolume(const RGuest70 *g, uint32_t obj, uint32_t v, RCall8 call);
/* FUN_00203e80: call(obj + 0xc, word +8 + 0x6c, word +4). */
void RFwdTailArgs(const RGuest70 *g, uint32_t obj, RCall8 call);
/* FUN_0020b630: call(p, p[0], p[1]). FUN_00214132: call(p, p[0]). */
void RFwdPairWords(const RGuest70 *g, uint32_t p, RCall8 call);
void RFwdFirstWord(const RGuest70 *g, uint32_t p, RCall8 call);
/* FUN_0020e270: call(a, word rec + 4, b, c, rec). FUN_0020e2b4: call(a, rec, word rec + 8, word rec + 0xc).
 * FUN_002116bc: call(a, rec, word rec + 8, b, c). FUN_00211700: call(obj, rec, word +0x58, 0). */
void RFwdRecWord4(const RGuest70 *g, uint32_t a, uint32_t rec, uint32_t b, uint32_t c, RCall8 call);
void RFwdRecWords8c(const RGuest70 *g, uint32_t a, uint32_t rec, RCall8 call);
void RFwdRecWord8(const RGuest70 *g, uint32_t a, uint32_t rec, uint32_t b, uint32_t c, RCall8 call);
void RFwdWithWord58(const RGuest70 *g, uint32_t obj, uint32_t rec, RCall8 call);
/* FUN_0020ffe6: call(a, rec word 8, 1, 0, rec word 0, rec word 4). */
void RFwdRecReorder(const RGuest70 *g, uint32_t a, uint32_t rec, RCall8 call);
/* FUN_00224d1c: call(a, b + 8), returns a. FUN_002464ac: call(a), returns a. */
uint32_t RFwdReturnFirst(uint32_t a, uint32_t b, RCall8 call);
/* FUN_00258854: call(word rec + 8, rec, short at (word obj + 0x14), (word obj + 0x14) + 2). FUN_002597bc: call(word rec
 * + 8, rec, word obj + 0x14), returns 0. */
void RFwdPairFromObj(const RGuest70 *g, uint32_t obj, uint32_t rec, RCall8 call);
uint32_t RFwdWordFromObj(const RGuest70 *g, uint32_t obj, uint32_t rec, RCall8 call);
/* FUN_00275908, FUN_002759a1, FUN_00276b58, FUN_00276bfc: call(static object address, its trailing word value). */
void RFwdStaticDtor(uint32_t addr, uint32_t value, RCall8 call);
#endif

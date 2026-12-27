#ifndef RLEAF111_H
#define RLEAF111_H
#include <stdint.h>
#include "RLeaf70.h"
#include "RLeaf75.h"
#include "RLeaf78.h"
#include "RLeaf109.h"

/* Hundred-and-eleventh batch: helpers that carry doubles and x87 float results. Doubles sit at guest addresses as two
 * words (low first); callees returning a value in st0 are RFloatCall111 / RDoubleCall111 here. */
typedef float (*RFloatCall111)(uint32_t a);
typedef double (*RDoubleCall111)(uint32_t a);
typedef float (*RFloatVcall111)(uint32_t self, uint32_t slot);

/* FUN_001f55ca: q set: pd = slot 8 of q (address of a double); f = float result of slot 0x20 of q; slot 0x44 of p with
 * (0, 0, 0, float bits of (float)((double)f * (double at q + 4 / double at pd)), 0). */
void RScaleByRatio(const RGuest70 *g, uint32_t p, uint32_t q, RVcall75 vc, RFloatVcall111 vf);
/* FUN_0021c7a8: o = word p + 0x3c; n == -1: f = getF(o); else f = (float)((double)(unsigned)n * 0.001 * double at o +
 * word (word o - 0xc) + 100); set(o, f) with f as bits. Returns 0. */
uint32_t RSeekSeconds(const RGuest70 *g, uint32_t p, int32_t n, RFloatCall111 getF, RCall8 set);
/* FUN_0021d082: o = word p + 0x3c, i = word (word o - 0xc): RDoubleToU32((double)getF(o) / double at o + i + 100 *
 * 1000.0). */
uint32_t RScaledMillis(const RGuest70 *g, uint32_t p, RFloatCall111 getF);
/* FUN_001b5f2a: pd = rates(p + 0xc) (two doubles a, b): d = t * b + a, double p + 0x3c = d; 0.01 <= d - double p +
 * 0x34: double p + 0x34 = d, sink(word p, RDoubleToU32(d * 100)); returns ~-(byte (word p + 0x54) == 0) & 0xffffff80.
 */
uint32_t RAdvanceClock(const RGuest70 *g, uint32_t p, double t, RCall8 rates, RCall8 sink);
/* FUN_0020385a: formats at p1 and p2 (double rate, word +8 = format): rates both <= 44100: format != 'lpcm': returns
 * format == 'lpcm'; rates unequal: the larger over the smaller is a whole number; otherwise true. */
int RRatesCompatible(const RGuest70 *g, uint32_t p1, uint32_t p2);
/* FUN_002052a4: the doubles at p + 0x10 and p + 8 copied to scratch and scratch + 8: RDoubleToU32(f(scratch)). */
uint32_t RClampedFromPair(const RGuest70 *g, uint32_t p, uint32_t scratch, RDoubleCall111 f);
/* FUN_0020539e: double p + 8 = t; u = RDoubleToU32(f(p)); word p + 0x18 < u: over(). */
void RSetAndCheckLimit(const RGuest70 *g, uint32_t p, double t, RDoubleCall111 f, RCall8 over);
/* FUN_002056da: u from FUN_002052a4's steps; (u >> 16) * 65536.0f + (u & 0xffff) < ((w >> 16) * 65536.0f + (w &
 * 0xffff)) * float at fAddr, w = word p + 0x18. */
int RBelowLimit111(const RGuest70 *g, uint32_t p, uint32_t scratch, uint32_t fAddr, RDoubleCall111 f);
/* FUN_0026b084: t = double at tp; f = getF(p); hook word p + 0x110 set and hook(1, t / (double)f, word p + 0x114) != 0:
 * byte p + 0x119 = 1, 0xffffdd48; else flags & 4 ? 0xffffffd9 : 0. */
uint32_t RRateHook(const RGuest70 *g, uint32_t p, uint32_t tp, uint8_t flags, RFloatCall111 getF,
                   int16_t (*hook)(uint32_t one, double ratio, uint32_t ctx));
/* FUN_000520aa: word p + 0x870 set: code 4, s = lookup(word p + 0x870, 4): s set: d = atoi-like(s) as float, rel(s),
 * return d; otherwise 7.0f. */
float RReadDefaultLevel(const RGuest70 *g, uint32_t p, uint32_t (*lookup)(uint32_t h, uint32_t code),
                        double (*toD)(uint32_t s), RCall8 rel);
/* FUN_00052114: word p + 0x870 set: text = "%2.1f" of f (six bytes, zeros when f == 0); put(word p + 0x870, text,
 * strlen) ; returns f. */
float RShowLevel(const RGuest70 *g, uint32_t p, float f, void (*put)(uint32_t h, const char *text, unsigned len));
#endif
